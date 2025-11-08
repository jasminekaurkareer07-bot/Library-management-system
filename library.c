#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100  // maximum number of books

// structure to store book details
struct Book {
    int id;
    char title[50];
    char author[50];
    float price;
};

// global array of books and count variable
struct Book library[MAX];
int count = 0;

// function declarations
void addBook();
void displayBooks();
void searchBook();
void saveToFile();
void loadFromFile();

// main function
int main() {
    int choice;
    loadFromFile();  // load saved books from file if any

    do {
        printf("\n===== 📚 LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. View All Books\n");
        printf("3. Search Book by ID\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 0: 
                printf("\n💾 Saving data and exiting...\n");
                saveToFile();
                break;
            default: printf("\n❌ Invalid choice! Try again.\n");
        }
    } while(choice != 0);

    return 0;
}

// function to add a book
void addBook() {
    if (count >= MAX) {
        printf("\n❌ Library is full!\n");
        return;
    }

    struct Book b;
    printf("\n--- Add New Book ---\n");
    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    getchar(); // to consume newline

    printf("Enter Book Title: ");
    fgets(b.title, sizeof(b.title), stdin);
    b.title[strcspn(b.title, "\n")] = 0; // remove newline

    printf("Enter Author Name: ");
    fgets(b.author, sizeof(b.author), stdin);
    b.author[strcspn(b.author, "\n")] = 0;

    printf("Enter Price: ");
    scanf("%f", &b.price);

    library[count++] = b;
    printf("\n✅ Book added successfully!\n");
    saveToFile();
}

// function to display all books
void displayBooks() {
    if (count == 0) {
        printf("\nNo books available in library.\n");
        return;
    }

    printf("\n--- Library Books ---\n");
    printf("%-5s %-25s %-20s %-10s\n", "ID", "Title", "Author", "Price");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-25s %-20s ₹%-10.2f\n", 
            library[i].id, library[i].title, library[i].author, library[i].price);
    }
}

// function to search a book by ID
void searchBook() {
    int id, found = 0;
    printf("\nEnter Book ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (library[i].id == id) {
            printf("\nBook Found!\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\nPrice: ₹%.2f\n",
                   library[i].id, library[i].title, library[i].author, library[i].price);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\n❌ Book not found!\n");
    }
}

// save books to file
void saveToFile() {
    FILE *fp = fopen("library.dat", "wb");
    if (!fp) {
        printf("\nError saving file!\n");
        return;
    }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(library, sizeof(struct Book), count, fp);
    fclose(fp);
}

// load books from file
void loadFromFile() {
    FILE *fp = fopen("library.dat", "rb");
    if (!fp) return;
    fread(&count, sizeof(int), 1, fp);
    fread(library, sizeof(struct Book), count, fp);
    fclose(fp);
}