#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

static int ShowMainMenu();
static int ShowUseMenu();
static void ShowInsertMenu();
static void ShowPrintMenu();

Book *book_create(char *key, char *title);
Book *book_create(char *key, char *title){
    Book *b = NULL;

    b = (Book*)calloc(1, sizeof(Book));
    if (b == NULL) {
        return NULL;
    }
    
    strcpy(b->book_id, key);
    strcpy(b->title, title);

    b->title_len = (size_t)len(title);

    return b;
}

void book_free(Book *book);
void book_free(Book *book){
    if(book){
        free(book);
    }
}


int main(void) {
    int use_check, nChoice = 0;

    do {
        nChoice = ShowMainMenu();
        switch (nChoice) {
            case 1: {
                use_check = ShowUseMenu();
            }
                break;

            case 2: {
                if(use_check == 1) {
		            ShowInsertMenu();
                }
                else {
                    printf("Select a table with 'use' before Inserting\n");
                }    
            }
                break;

            case 3: {
                if(use_check == 1) {      
		            ShowPrintMenu();
                }
                else {
                    printf("Select a table with 'use' before Printing\n");
                } 
            }
		    break;

            case 4: {
                printf("Bye Bye\n\n");
            }
                break;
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
        if (!fgets(buf, 16, stdin))
            /* reading input failed, give up: */
            nSelected =0;
        else
            /* have some input, convert it to integer: */
            nSelected = atoi(buf);
        printf("\n");

        if ((nSelected < 1) || (nSelected > 4)) {
            printf("You have entered an invalid choice. Please try again\n\n\n");
        }
    } while ((nSelected < 1) || (nSelected > 4));

    return nSelected;
}

int ShowUseMenu() {
    char buf[100];
    int used = 0;

    printf("Enter the name of the data table: ");
    if (!fgets(buf, 100, stdin)){
        /* reading input failed, give up: */ 
        printf("reading input failed\n");
        return used;
    } else {
        /* have some input: */
        if(createTable(buf) == true) {
            used = 1;
        }
        else { 
            printf("createTable failed\n");
        }
    } 
    printf("\n");

    return used;
}

void ShowInsertMenu() {
    char key[PK_SIZE];
    char title[100];

    printf("Enter the key of the book: ");
    if (!fgets(key, PK_SIZE, stdin)){
        /* reading input failed, give up: */ 
        printf("reading key failed\n");
        return;
    }
    printf("\nEnter the title of the book: ");
    if (!fgets(title, 100, stdin)){
        /* reading input failed, give up: */ 
        printf("reading title failed\n");
        return;
    printf("\n");

    addTableEntry(book_create(key, title), )

    return;
}

/*

void Stock() {
    SQLQuery("select quantityinstock from products where productcode = '%s';", "ProductId", NULL, 0);
}

void Find() {
    SQLQuery("select productcode, productname from products where productname LIKE '%%%s%%' ORDER BY productcode;", "Nombre del producto", NULL, 0);
}

int ShowCustomersSubMenu() {
    int nSelected = 0;
    char buf[16];

    do {

        printf(" (1) Find\n"
               " (2) List Products\n"
               " (3) Balance\n"
               " (4) Back\n\n");

        printf("Enter a number that corresponds to your choice > ");
        if (!fgets(buf, 16, stdin))
            /* reading input failed, give up:  
            nSelected =0;
        else
            /* have some input, convert it to integer:  
            nSelected = atoi(buf);
        printf("\n");


        if ((nSelected < 1) || (nSelected > 4)) {
            printf("You have entered an invalid choice. Please try again\n\n\n");
        }
    } while ((nSelected < 1) || (nSelected > 4));

    return nSelected;
}

/**
 * @brief Shows and processes the fairy menu.
 *
 * This function implements a loop that prints the fairy
 * menu, analyze the user selection and prints
 * the selected fairy tail
 *
 * @return selected option
 * @author rmarabini
  

void ShowCustomersMenu() {
    int nChoice = 0;

    do {
        nChoice = ShowCustomersSubMenu();
        switch (nChoice) {
            case 1: {
                FindCustomers();
            	break;
            }

            case 2: {
                ListProducts();
            	break;
            }

            case 3: {
		Balance();
		break;
            }

            case 4: {
		return;
            }
                break;

        }
    } while (nChoice != 4);

}
void FindCustomers() {
    SQLQuery("select customername, contactfirstname, contactlastname, customernumber from customers where contactfirstname LIKE '%%%s%%' OR contactlastname LIKE '%%%s%%' ORDER BY customernumber;", "Nombre de contacto", NULL, 0);
}
void ListProducts() {
    SQLQuery("select productname, SUM(quantityordered) from customers NATURAL JOIN orders NATURAL JOIN orderdetails NATURAL JOIN products where customernumber = '%s' GROUP BY productname ORDER BY MIN(productcode);", "Customernumber", NULL, 0);
}

void Balance() {
    SQLQuery("WITH paid_money(paid_money) AS (SELECT SUM(amount) FROM payments WHERE customernumber = '%s' GROUP BY customernumber), total_money(total_money) AS (SELECT SUM(quantityordered*priceeach) FROM orderdetails NATURAL JOIN Orders WHERE customernumber = '%s' GROUP BY customernumber) select (total_money - paid_money) FROM total_money CROSS JOIN paid_money;", "Customernumber", NULL, 0);
}

int ShowOrdersSubMenu() {
    int nSelected = 0;
    char buf[16];

    do {

        printf(" (1) Open\n"
               " (2) Range\n"
               " (3) Detail\n"
               " (4) Back\n\n");

        printf("Enter a number that corresponds to your choice > ");
        if (!fgets(buf, 16, stdin))
            /* reading input failed, give up:  
            nSelected =0;
        else
            /* have some input, convert it to integer:  
            nSelected = atoi(buf);
        printf("\n");


        if ((nSelected < 1) || (nSelected > 4)) {
            printf("You have entered an invalid choice. Please try again\n\n\n");
        }
    } while ((nSelected < 1) || (nSelected > 4));

    return nSelected;
}

/**
 * @brief Shows and processes the fairy menu.
 *
 * This function implements a loop that prints the fairy
 * menu, analyze the user selection and prints
 * the selected fairy tail
 *
 * @return selected option
 * @author rmarabini
  

void ShowOrdersMenu() {
    int nChoice = 0;

    do {
        nChoice = ShowOrdersSubMenu();
        switch (nChoice) {
            case 1: {
                Open();
            	break;
            }

            case 2: {
                Range();
            	break;
            }

            case 3: {
		Detail();
		break;
            }

            case 4: {
		return;
            }
                break;

        }
    } while (nChoice != 4);

}
void Open() {
    SQLQuery("select ordernumber from orders where shippeddate IS NULL ORDER BY ordernumber;", "Ordernumber", NULL, 0);
}
void Range() {
    SQLQuery("select ordernumber, orderdate, shippeddate from orders where orderdate BETWEEN SPLIT_PART('%s', ' - ', 1)::date AND SPLIT_PART('%s', ' - ', 2)::date ORDER BY ordernumber;", "Fechas (YYYY-MM-DD - YYYY-MM-DD)", NULL, 0);
}

void Detail() {
    SQLQuery("WITH info AS (SELECT 1 AS orden, 0 AS linea, orderdate::text AS c1, status::text AS c2, NULL::text AS c3 FROM orders WHERE ordernumber = '%s'), coste AS (SELECT 2 AS orden, 0 AS linea, SUM(quantityordered * priceeach)::text AS c1, NULL::text AS c2, NULL::text AS c3 FROM orderdetails WHERE ordernumber = '%s'), prod AS (SELECT 3 AS orden, orderlinenumber AS linea, productcode::text AS c1, quantityordered::text AS c2, priceeach::text AS c3 FROM orderdetails WHERE ordernumber = '%s') SELECT c1, c2, c3 FROM (SELECT * FROM info UNION ALL SELECT * FROM coste UNION ALL SELECT * FROM prod) AS t ORDER BY orden, linea;", "Ordernumber", NULL, 0);
}
*/