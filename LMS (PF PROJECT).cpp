#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_BOOKS 100
#define MAX_USERS 50
#define FILE_BOOKS "books.dat"
#define FILE_USERS "users.dat"
// ==== STRUCTURES ====
struct Book {
    int id;
    char title[100];
    char author[100];
    int quantity;
    int issued;
    int favorites[20];
    int favCount;
};
struct User {
    char username[50];
    char password[50];
    int role; // 1 Admin, 2 Librarian, 3 Member
    int issuedCount;    
    int favorites[20];
    int favCount;
};
struct Book books[MAX_BOOKS];
struct User users[MAX_USERS];

int bookCount = 0;
int userCount = 0;

int role = 0;
char currentUser[50];

// === FILE HANDLING ====

void loadBooks() {
    FILE *fp = fopen(FILE_BOOKS, "rb");
    if(fp == NULL) return;
    bookCount = fread(books, sizeof(struct Book), MAX_BOOKS, fp);
    fclose(fp);
}

void saveBooks() {
    FILE *fp = fopen(FILE_BOOKS, "wb");
    fwrite(books, sizeof(struct Book), bookCount, fp);
    fclose(fp);
}

void loadUsers() {
    FILE *fp = fopen(FILE_USERS, "rb");
    if(fp == NULL) return;
    userCount = fread(users, sizeof(struct User), MAX_USERS, fp);
    fclose(fp);
}

void saveUsers() {
    FILE *fp = fopen(FILE_USERS, "wb");
    fwrite(users, sizeof(struct User), userCount, fp);
    fclose(fp);
}

// == SIGNUP ==

void signup() {
    printf("\n===== SIGNUP (MEMBER ONLY) =====\n");

    printf("Enter Username: ");
    scanf("%s", users[userCount].username);

    printf("Enter Password: ");
    scanf("%s", users[userCount].password);

    users[userCount].role = 3;
    users[userCount].issuedCount = 0;

    userCount++;
    saveUsers();

    printf("Signup successful! Now login.\n");
}

// === LOGIN ===

int login() {
    char u[50], p[50];

    printf("\n===== LOGIN =====\n");

    printf("Enter Username: ");
    scanf("%s", u);

    printf("Enter Password: ");
    scanf("%s", p);

    for(int i=0;i<userCount;i++) {
        if(strcmp(users[i].username,u)==0 && strcmp(users[i].password,p)==0) {
            role = users[i].role;
            strcpy(currentUser,u);
            printf("Login successful! Welcome %s\n", currentUser);
            return 1;
        }
    }

    printf("Invalid login!\n");
    return 0;
}

// === BOOK FUNCTIONS ===

void displayBooks() {
    printf("\n===== BOOK LIST =====\n");

    for(int i=0;i<bookCount;i++) {
        printf("ID: %d | Title: %s | Author: %s | Qty: %d | Issued: %d\n",
        books[i].id, books[i].title, books[i].author, books[i].quantity, books[i].issued);
    }
}

void addBook() {
    if(role==3) {
        printf("Access denied! Members cannot add books.\n");
        return;
    }

    printf("Enter Book ID: ");
    scanf("%d", &books[bookCount].id);

    getchar();

    printf("Enter Title: ");
    fgets(books[bookCount].title,100,stdin);
    books[bookCount].title[strcspn(books[bookCount].title,"\n")] = 0;

    printf("Enter Author: ");
    fgets(books[bookCount].author,100,stdin);
    books[bookCount].author[strcspn(books[bookCount].author,"\n")] = 0;

    printf("Enter Quantity: ");
    scanf("%d", &books[bookCount].quantity);

    books[bookCount].issued = 0;

    bookCount++;
    saveBooks();

    printf("Book added successfully!\n");
}

void searchBook() {
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);

    for(int i=0;i<bookCount;i++) {
        if(books[i].id==id) {
            printf("Found: %s by %s\n", books[i].title, books[i].author);
            return;
        }
    }

    printf("Book not found!\n");
}

void issueBook() {
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);

    for(int i=0;i<bookCount;i++) {
        if(books[i].id==id) {
            if(books[i].issued < books[i].quantity) {
                books[i].issued++;
                saveBooks();
                printf("Book issued successfully!\n");
            } else {
                printf("No copies available!\n");
            }
            return;
        }
    }
}

void returnBook() {
    int id;
    printf("Enter Book ID: ");
    scanf("%d", &id);

    for(int i=0;i<bookCount;i++) {
        if(books[i].id==id) {
            if(books[i].issued>0) {
                books[i].issued--;
                saveBooks();
                printf("Book returned successfully!\n");
            }
            return;
        }
    }
}

// === DELETE BOOK ===

void deleteBook() {
    if(role != 1 && role != 2) {
        printf("Access denied! Only Admin and Librarian can delete books.\n");
        return;
    }

    int id;
    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    for(int i=0; i<bookCount; i++) {
        if(books[i].id == id) {

            for(int j=i; j<bookCount-1; j++) {
                books[j] = books[j+1];
            }

            bookCount--;
            saveBooks();

            printf("Book deleted successfully!\n");
            return;
        }
    }

    printf("Book not found!\n");
}
//=== FAVORITE BOOKS ===

void addFavorites() {

    int id;
    int currentUserIndex = -1;

    printf("Enter Book ID: ");
    scanf("%d", &id);

    // Find current user
    for(int i = 0; i < userCount; i++) {
        if(strcmp(users[i].username, currentUser) == 0) {
            currentUserIndex = i;
            break;
        }
    }

    if(currentUserIndex == -1) {
        printf("User not found!\n");
        return;
    }

    // Check favorite limit
    if(users[currentUserIndex].favCount >= 20) {
        printf("Favorite list is full!\n");
        return;
    }

    // Check duplicate
    for(int i = 0; i < users[currentUserIndex].favCount; i++) {
        if(users[currentUserIndex].favorites[i] == id) {
            printf("Book already in favorites!\n");
            return;
        }
    }

    // Check if book exists
    for(int i = 0; i < bookCount; i++) {

        if(books[i].id == id) {

            users[currentUserIndex]
                .favorites[users[currentUserIndex].favCount] = id;

            users[currentUserIndex].favCount++;

            saveUsers();

            printf("Book added to favorites successfully!\n");
            return;
        }
    }

    printf("Book not found!\n");
}

void viewFavourites() {

    int currentUserIndex = -1;

    for(int i = 0; i < userCount; i++) {
        if(strcmp(users[i].username, currentUser) == 0) {
            currentUserIndex = i;
            break;
        }
    }

    if(currentUserIndex == -1) {
        printf("User not found!\n");
        return;
    }

    if(users[currentUserIndex].favCount == 0) {
        printf("No favorite books available.\n");
        return;
    }

    printf("\n===== YOUR FAVORITE BOOKS =====\n");

    for(int i = 0; i < users[currentUserIndex].favCount; i++) {

        int favBookID =
            users[currentUserIndex].favorites[i];

        for(int j = 0; j < bookCount; j++) {

            if(books[j].id == favBookID) {

                printf("ID: %d | Title: %s | Author: %s\n",
                       books[j].id,
                       books[j].title,
                       books[j].author);
            }
        }
    }
}

void removeFavorites() {

    int id;
    int currentUserIndex = -1;

    printf("Enter Book ID to remove: ");
    scanf("%d", &id);

    for(int i = 0; i < userCount; i++) {
        if(strcmp(users[i].username, currentUser) == 0) {
            currentUserIndex = i;
            break;
        }
    }

    if(currentUserIndex == -1) {
        printf("User not found!\n");
        return;
    }

    for(int i = 0; i < users[currentUserIndex].favCount; i++) {

        if(users[currentUserIndex].favorites[i] == id) {

            for(int j = i;
                j < users[currentUserIndex].favCount - 1;
                j++) {

                users[currentUserIndex].favorites[j] =
                users[currentUserIndex].favorites[j + 1];
            }

            users[currentUserIndex].favCount--;

            saveUsers();

            printf("Book removed from favorites!\n");
            return;
        }
    }

    printf("Book not found in favorites!\n");
}
// === MENU ===

void menu() {
    int c;
    loadBooks;
    loadUsers;

    while(1) {
        printf("\n\n===\n");
        printf("LOGIN USER: %s\n", currentUser);
        printf("ROLE: %d (1 Admin | 2 Librarian | 3 Member)\n", role);
        printf("===\n");

        printf("1. Display Books\n");
        printf("2. Search Book\n");
        printf("3. Add Book (Admin/Librarian)\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. Delete Book (Admin/Librarian)\n");
        printf("7. Add Book to Favourites\n");
        printf("8. Remove Favorite Book\n");
        printf("0. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &c);

        switch(c) {
            case 1:
			 displayBooks();
			 break;
            case 2:
			 searchBook();
			  break;
            case 3:
			 addBook(); 
			 break;
            case 4:
			 issueBook();
			  break;
            case 5:
			 returnBook();
			  break;
            case 6: 
			deleteBook(); 
			break;
            case 7:
			 addFavorites();
			  break;
            case 8:
			 removeFavorites();
			  break;
            case 0:
			 saveBooks();
			  saveUsers();
			  exit(0);
            default:
			 printf("Invalid choice!\n");
        }
    }
}

// ================= MAIN =================

int main() {
    loadBooks();
    loadUsers();

    // Default accounts
    if(userCount==0) {
        strcpy(users[0].username,"admin");
        strcpy(users[0].password,"admin123");
        users[0].role=1;

        strcpy(users[1].username,"librarian");
        strcpy(users[1].password,"lib123");
        users[1].role=2;

        userCount=2;
        saveUsers();
    }

    printf("====\n");
    printf("1. SIGNUP\n");
    printf("2. LOGIN\n");
    printf("====\n");

    int x;
    printf("Enter choice: ");
    scanf("%d", &x);

    if(x==1) signup();

    if(!login()) return 0;

    menu();

    return 0;
}
