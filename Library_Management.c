
#include <stdio.h>
#include <string.h>

// Structure to represent a Book
struct Book {
    int bookID;
    char title[50];
    char author[50];
    int availableCopies;
    int totalCopies;
};

// Function to add a book
void addBook(struct Book *library, int *count) {

    printf("Enter Book ID: ");
    scanf("%d", &library[*count].bookID);
    getchar();

    printf("Enter Book Title: ");
    fgets(library[*count].title, 50, stdin);
    library[*count].title[strcspn(library[*count].title, "\n")] = '\0';

    printf("Enter Author Name: ");
    fgets(library[*count].author, 50, stdin);
    library[*count].author[strcspn(library[*count].author, "\n")] = '\0';

    printf("Enter Number of Copies: ");
    scanf("%d", &library[*count].totalCopies);

    library[*count].availableCopies = library[*count].totalCopies;

    (*count)++;

    printf("Book added successfully!\n");
}

// Function to display all books
void displayBooks(struct Book *library, int count) {

    if (count == 0) {
        printf("No books available in the library.\n");
    } else {

        printf("\nList of Books:\n");
        printf("ID\tTitle\t\tAuthor\t\tAvailable\tTotal\n");

        for (int i = 0; i < count; i++) {

            printf("%d\t%s\t\t%s\t\t%d\t\t%d\n",
                library[i].bookID,
                library[i].title,
                library[i].author,
                library[i].availableCopies,
                library[i].totalCopies);
        }
    }
}

// Function to issue a book
void issueBook(struct Book *library, int count) {

    int id;
    int found = 0;

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {

        if (library[i].bookID == id) {

            if (library[i].availableCopies > 0) {

                library[i].availableCopies--;

                printf("Successfully issued the book: %s\n",
                    library[i].title);

            } else {
                printf("No copies are available.\n");
            }

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Book not found.\n");
    }
}

// Main function
int main() {

    struct Book library[100];

    int count = 0;
    int choice;

    while (1) {

        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Issue Book\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addBook(library, &count);
                break;

            case 2:
                displayBooks(library, count);
                break;

            case 3:
                issueBook(library, count);
                break;

            case 4:
                printf("Exiting Library Management System...\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
