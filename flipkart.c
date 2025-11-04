#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERNAME 20
#define MAX_PASSWORD 20

// Product structure
typedef struct Product {
    char name[50];
    float price;
    struct Product *next;
} Product;

// User structure
typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
} User;

// Shopping cart structure
typedef struct {
    Product *head;
    int count;
} ShoppingCart;
	
// Function to create a new product
Product* createProduct(char name[], float price) {
    Product *newProduct = (Product*)malloc(sizeof(Product));
    if (newProduct == NULL) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    strcpy(newProduct->name, name);
    newProduct->price = price;
    newProduct->next = NULL;
    return newProduct;
}

// Function to add a product to the shopping cart
void addProduct(ShoppingCart *cart, Product *product) {
    if (cart->head == NULL) {
        cart->head = product;
    } else {
        Product *current = cart->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = product;
    }
    cart->count++;
}

// Function to calculate the total price of products in the shopping cart
float calculateTotalPrice(ShoppingCart *cart) {
    float totalPrice = 0;
    Product *current = cart->head;
    while (current != NULL) {
        totalPrice += current->price;
        current = current->next;
    }
    return totalPrice;
}

// Function to prompt the user for login details
void login(User *user) {
    printf("Enter your username: ");
    scanf("%s", user->username);
    printf("Enter your password: ");
    scanf("%s", user->password);
}

int main() {
    ShoppingCart cart = { .head = NULL, .count = 0 }; // Initialize the shopping cart
    Product *product;
    User user;

    printf("Welcome to Flipkart!\n");

    // Login
    login(&user);

    // Add products to the shopping cart
    printf("Enter product details (name price):\n");
    while (1) {
        char name[50];
        float price;
        printf("Enter product name (or type 'done' to finish): ");
        scanf("%s", name);
        if (strcmp(name, "done") == 0) {
            break;
        }
        printf("Enter product price: ");
        scanf("%f", &price);
        product = createProduct(name, price);
        addProduct(&cart, product);
    }

    // Display total price
    float totalPrice = calculateTotalPrice(&cart);
    printf("Total Price: $%.2f\n", totalPrice);

    // Free allocated memory for products
    Product *temp;
    while (cart.head != NULL) {
        temp = cart.head;
        cart.head = cart.head->next;
        free(temp);
    }

    return 0;
}
