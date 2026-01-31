#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_MEMBERS 50

struct Book {
    int id;
    char title[50];
    char author[50];
    int quantity;
};

struct Member {
    int id;
    char name[50];
    char contact[15];
};

struct Issue {
    int bookId;
    int memberId;
    char issueDate[15];
};

struct Book books[MAX_BOOKS];
struct Member members[MAX_MEMBERS];
struct Issue issues[200];

int bookCount = 0, memberCount = 0, issueCount = 0;

void addBook();
void updateBook();
void deleteBook();
void addMember();
void issueBook();
void returnBook();
void displayBooks();
void booksIssuedToMember();
void searchBook();
void saveData();
void loadData();
int findBook(int id);
int findMember(int id);

int main() {
    int choice;
    loadData();

    do {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====");
        printf("\n1. Add Book");
        printf("\n2. Update Book");
        printf("\n3. Delete Book");
        printf("\n4. Add Member");
        printf("\n5. Issue Book");
        printf("\n6. Return Book");
        printf("\n7. Display Available Books");
        printf("\n8. Show Books Issued to Member");
        printf("\n9. Search Book");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: updateBook(); break;
            case 3: deleteBook(); break;
            case 4: addMember(); break;
            case 5: issueBook(); break;
            case 6: returnBook(); break;
            case 7: displayBooks(); break;
            case 8: booksIssuedToMember(); break;
            case 9: searchBook(); break;
            case 0: saveData(); printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}

void addBook() {
    printf("Enter Book ID: ");
    scanf("%d", &books[bookCount].id);
    printf("Enter Title: ");
    scanf(" %[^\n]", books[bookCount].title);
    printf("Enter Author: ");
    scanf(" %[^\n]", books[bookCount].author);
    printf("Enter Quantity: ");
    scanf("%d", &books[bookCount].quantity);
    bookCount++;
    printf("Book added successfully!\n");
}

void updateBook() {
    int id = findBook(0);
    if (id == -1) return;
    printf("Enter new quantity: ");
    scanf("%d", &books[id].quantity);
    printf("Book updated successfully!\n");
}

void deleteBook() {
    int id = findBook(0);
    if (id == -1) return;
    for (int i = id; i < bookCount - 1; i++)
        books[i] = books[i + 1];
    bookCount--;
    printf("Book deleted successfully!\n");
}

void addMember() {
    printf("Enter Member ID: ");
    scanf("%d", &members[memberCount].id);
    printf("Enter Name: ");
    scanf(" %[^\n]", members[memberCount].name);
    printf("Enter Contact Number: ");
    scanf(" %[^\n]", members[memberCount].contact);
    memberCount++;
    printf("Member added successfully!\n");
}

void issueBook() {
    int b = findBook(1);
    int m = findMember(1);

    if (b == -1 || m == -1) return;

    if (books[b].quantity == 0) {
        printf("Book not available!\n");
        return;
    }

    books[b].quantity--;
    issues[issueCount].bookId = books[b].id;
    issues[issueCount].memberId = members[m].id;
    printf("Enter Issue Date (dd/mm/yyyy): ");
    scanf(" %[^\n]", issues[issueCount].issueDate);
    issueCount++;

    printf("Book issued successfully!\n");
}

void returnBook() {
    int bookId;
    printf("Enter Book ID to return: ");
    scanf("%d", &bookId);

    for (int i = 0; i < issueCount; i++) {
        if (issues[i].bookId == bookId) {
            int b = findBook(2);
            books[b].quantity++;
            for (int j = i; j < issueCount - 1; j++)
                issues[j] = issues[j + 1];
            issueCount--;
            printf("Book returned successfully!\n");
            return;
        }
    }
    printf("Issue record not found!\n");
}

void displayBooks() {
    printf("\nID\tTitle\t\tAuthor\t\tQty\n");
    for (int i = 0; i < bookCount; i++)
        printf("%d\t%s\t%s\t%d\n",
               books[i].id, books[i].title,
               books[i].author, books[i].quantity);
}

void booksIssuedToMember() {
    int mid;
    printf("Enter Member ID: ");
    scanf("%d", &mid);

    for (int i = 0; i < issueCount; i++)
        if (issues[i].memberId == mid)
            printf("Book ID: %d | Date: %s\n",
                   issues[i].bookId, issues[i].issueDate);
}

void searchBook() {
    char key[50];
    printf("Enter title/author to search: ");
    scanf(" %[^\n]", key);

    for (int i = 0; i < bookCount; i++)
        if (strstr(books[i].title, key) || strstr(books[i].author, key))
            printf("ID:%d Title:%s Author:%s Qty:%d\n",
                   books[i].id, books[i].title,
                   books[i].author, books[i].quantity);
}

void saveData() {
    FILE *fp = fopen("library.dat", "wb");
    fwrite(&bookCount, sizeof(int), 1, fp);
    fwrite(books, sizeof(struct Book), bookCount, fp);
    fwrite(&memberCount, sizeof(int), 1, fp);
    fwrite(members, sizeof(struct Member), memberCount, fp);
    fwrite(&issueCount, sizeof(int), 1, fp);
    fwrite(issues, sizeof(struct Issue), issueCount, fp);
    fclose(fp);
}

void loadData() {
    FILE *fp = fopen("library.dat", "rb");
    if (!fp) return;
    fread(&bookCount, sizeof(int), 1, fp);
    fread(books, sizeof(struct Book), bookCount, fp);
    fread(&memberCount, sizeof(int), 1, fp);
    fread(members, sizeof(struct Member), memberCount, fp);
    fread(&issueCount, sizeof(int), 1, fp);
    fread(issues, sizeof(struct Issue), issueCount, fp);
    fclose(fp);
}

int findBook(int show) {
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);
    for (int i = 0; i < bookCount; i++)
        if (books[i].id == id)
            return i;
    printf("Book not found!\n");
    return -1;
}

int findMember(int show) {
    int id;
    printf("Enter Member ID: ");
    scanf("%d", &id);
    for (int i = 0; i < memberCount; i++)
        if (members[i].id == id)
            return i;
    printf("Member not found!\n");
    return -1;
}