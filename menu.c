#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "utils.h"

static int ShowMainMenu();
static char *ShowUseMenu();
static void ShowInsertMenu(char *tableName);
static void ShowPrintMenu(char *tableName);

/* Función auxiliar para obtener el nombre del fichero de índice (.idx) a partir de la tabla (.dat) */
static void getIndexName(const char *tableName, char *indexName) {
    strcpy(indexName, tableName);
    char *dot = strrchr(indexName, '.');
    if (dot != NULL) {
        strcpy(dot, ".idx");
    } else {
        strcat(indexName, ".idx");
    }
}

Book *book_create(char *key, char *title) {
    Book *b = (Book *)calloc(1, sizeof(Book));
    if (b == NULL) {
        return NULL;
    }

    strncpy(b->book_id, key, PK_SIZE);
    b->title_len = strlen(title);
    
    b->title = (char *)malloc((b->title_len + 1) * sizeof(char));
    if (b->title == NULL) {
        free(b);
        return NULL;
    }
    
    return b;
}

void book_free(Book *book) {
    if (book) {
        if (book->title) free(book->title);
        free(book);
    }
}

int main(void) {
    int nChoice = 0;
    char *newTable;
    char *tableName = NULL;

    do {
        nChoice = ShowMainMenu();
        switch (nChoice) {
            case 1: {
                newTable = ShowUseMenu();
                if (newTable != NULL) {
                    if (tableName != NULL) {
                        free(tableName);
                    }
                    tableName = newTable;
                }
                break;
            }

            case 2: {
                ShowInsertMenu(tableName);
                break;
            }

            case 3: {
                ShowPrintMenu(tableName);
                break;
            }

            case 4: {
                if (tableName != NULL) {
                    free(tableName);
                    tableName = NULL;
                }
                printf("Bye Bye\n\n");
                break;
            }
        }
    } while (nChoice != 4);

    return 0;
}

int ShowMainMenu() {
    int nSelected = 0;
    char buf[16];

    do {
        printf("Choose sub-menu\n");
        printf(" (1) Use\n"
               " (2) Insert\n"
               " (3) Print\n"
               " (4) Exit\n\n"
               "Enter a number that corresponds to your choice > ");
        if (!fgets(buf, sizeof(buf), stdin)) {
            nSelected = 0;
        } else {
            nSelected = atoi(buf);
        }
        printf("\n");

        if ((nSelected < 1) || (nSelected > 4)) {
            printf("You have entered an invalid choice. Please try again\n\n\n");
        }
    } while ((nSelected < 1) || (nSelected > 4));

    return nSelected;
}

char *ShowUseMenu() {
    char buf[100];
    char *tableName = NULL;

    printf("Enter the name of the data table: ");
    if (!fgets(buf, sizeof(buf), stdin)) {
        printf("reading input failed\n\n");
        return NULL;
    }

    /* Eliminar el salto de línea final */
    buf[strcspn(buf, "\r\n")] = '\0';

    if (strlen(buf) == 0) {
        printf("Table name cannot be empty\n\n");
        return NULL;
    }

    if (createTable(buf) == true) {
        tableName = (char *)malloc((strlen(buf) + 1) * sizeof(char));
        if (tableName == NULL) {
            fprintf(stderr, "Memory allocation error\n\n");
            return NULL;
        }
        strcpy(tableName, buf);
        printf("\n");
        return tableName;
    } else {
        printf("createTable failed\n\n");
        return NULL;
    }
}

void ShowInsertMenu(char *tableName) {
    char keyBuf[16];
    char title[100];
    char indexName[100];
    Book *book = NULL;

    if (!tableName) {
        fprintf(stderr, "Error: Select a table with 'Use' before inserting\n\n");
        return;
    }

    printf("Enter the key of the book: ");
    if (!fgets(keyBuf, sizeof(keyBuf), stdin)) {
        printf("reading key failed\n\n");
        return;
    }
    keyBuf[strcspn(keyBuf, "\r\n")] = '\0';

    if (strlen(keyBuf) != PK_SIZE) {
        fprintf(stderr, "Error: Key must be %d characters long\n\n", PK_SIZE);
        return;
    }

    printf("\nEnter the title of the book: ");
    if (!fgets(title, sizeof(title), stdin)) {
        printf("reading title failed\n\n");
        return;
    }
    title[strcspn(title, "\r\n")] = '\0';
    printf("\n");

    book = book_create(keyBuf, title);
    if (!book) {
        fprintf(stderr, "Error creating book in memory\n\n");
        return;
    }

    getIndexName(tableName, indexName);

    if (addTableEntry(book, tableName, indexName) == false) {
        fprintf(stderr, "Error inserting book into table\n\n");
    }

    book_free(book);
}

void ShowPrintMenu(char *tableName) {
    char indexName[100];

    if (!tableName) {
        fprintf(stderr, "Error: Select a table with 'Use' before printing\n\n");
        return;
    }

    getIndexName(tableName, indexName);

    printTree(4, indexName);
    printf("\n");
}