#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Book {
    int ID;
    char title[50];
    float price;
    int quantity;
};

struct Book* AllocateBooks(int n) {
    struct Book* allocated = (struct Book*) malloc(n * sizeof(struct Book));

    if (allocated == NULL) {
        printf("allocation Failed..");
        exit(0);
    }

    return allocated;
}

void inputBooks(struct Book *books, int n) {
    for (int i = 0; i < n; i++) {
        printf("Enter Book ID: ");
        scanf("%d", &books[i].ID);

        while (getchar() != '\n');

        printf("Enter Book Title: ");
        fgets(books[i].title, sizeof(books[i].title), stdin);
        books[i].title[strcspn(books[i].title, "\n")] = '\0';

        printf("Enter Price of Book %d: ", i + 1);
        scanf("%f", &books[i].price);

        printf("Enter quantity of Book %d: ", i + 1);
        scanf("%d", &books[i].quantity);
    }
}

void displayBooks(struct Book *books, int n) {
    printf("ID  Title  Price  Quantity\n");

    for (int i = 0; i < n; i++) {
        printf("%d  %s  %.2f  %d\n",
               books[i].ID, books[i].title,
               books[i].price, books[i].quantity);
    }
}

float calculateTotalValue(struct Book *books, int n) {
    float total_prices = 0;
    int total_quantity = 0;

    for (int i = 0; i < n; i++) {
        total_prices += books[i].price;
        total_quantity += books[i].quantity;
    }

    return total_prices * total_quantity;
}

int findMostExpensive(struct Book *books, int n) {
    float exp = books[0].price;
    int index = 0;

    for (int i = 0; i < n; i++) {
        if (exp < books[i].price) {
            exp = books[i].price;
            index = i;
        }
    }

    return index;
}

float calculateMedianPrice(struct Book *books, int n) {
    float* prices = (float*) calloc(n, sizeof(float));

    for (int i = 0; i < n; i++) {
        prices[i] = books[i].price;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1; j++) {
            if (prices[j] > prices[j + 1]) {
                float temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }
        }
    }

    if (n % 2 == 0) {
        float m = (prices[n / 2] + prices[(n / 2) + 1]) / 2;
        free(prices);
        return m;
    }
    else {
        float m = prices[n / 2];
        free(prices);
        return m;
    }
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
    float total = 0.0;

    for (int i = 0; i < n; i++) {
        if (books[i].quantity < 5) {
            (*reorderCount)++;

            int reorder = 10 - books[i].quantity;

            printf("%s - order %d copies - Rs.%.2f\n",
                   books[i].title, reorder,
                   0.80 * (books[i].price * reorder));

            total += 0.80 * (books[i].price * reorder);
        }
    }

    return total;
}

int main() {
    int n;

    printf("Enter the number of books: ");
    scanf("%d", &n);

    struct Book* library = AllocateBooks(n);

    inputBooks(library, n);
    displayBooks(library, n);

    float total_value = calculateTotalValue(library, n);
    printf("The Total Inventory value: Rs.%.2f\n", total_value);

    int most_exp = findMostExpensive(library, n);
    printf("The most expensive book: %s (Rs%.2f)\n",
           library[most_exp].title, library[most_exp].price);

    float median = calculateMedianPrice(library, n);
    printf("Median Price: Rs.%.2f\n", median);

    int reorderCount = 0;

    printf("Reorder report (stock below 5, restock to 10 copies): \n");

    float reorder_cost = calculateReorderCost(library, n, &reorderCount);

    if (reorderCount == 0) {
        printf("No books to be reordered.");
    }
    else {
        printf("Books to Reorder: %d\n", reorderCount);
        printf("Total Reorder Cost: %.2f", reorder_cost);
    }

    free(library);

    return 0;
}
