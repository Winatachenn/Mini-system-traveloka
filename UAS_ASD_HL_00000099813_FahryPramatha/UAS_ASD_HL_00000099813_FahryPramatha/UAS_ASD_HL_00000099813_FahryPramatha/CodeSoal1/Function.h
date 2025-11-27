#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Booking {
    char type[20];
    char name[50];
    char buyer_name[50];
    char destination[50];
    float price;
    int quantity;
    int day;
    int month;
    int year;
    int insurance;
};

struct TreeNode {
    struct Booking booking;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct TreeNode* createNode(struct Booking booking) {
    struct TreeNode* newNode = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    newNode->booking = booking;
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct TreeNode* search(struct TreeNode* root, char* name) {
    if (root == NULL || strcmp(root->booking.name, name) == 0)
        return root;
    if (strcmp(name, root->booking.name) < 0)
        return search(root->left, name);
    return search(root->right, name);
}

struct TreeNode* insert(struct TreeNode* node, struct Booking booking) {
    if (node == NULL) return createNode(booking);
    if (strcmp(booking.name, node->booking.name) < 0)
        node->left = insert(node->left, booking);
    else if (strcmp(booking.name, node->booking.name) > 0)
        node->right = insert(node->right, booking);
    return node;
}

struct TreeNode* minValueNode(struct TreeNode* node) {
    struct TreeNode* current = node;
    while (current && current->left != NULL)
        current = current->left;
    return current;
}

struct TreeNode* deleteNode(struct TreeNode* root, char* name) {
    if (root == NULL) return root;

    if (strcmp(name, root->booking.name) < 0)
        root->left = deleteNode(root->left, name);
    else if (strcmp(name, root->booking.name) > 0)
        root->right = deleteNode(root->right, name);
    else {
        if (root->left == NULL) {
            struct TreeNode* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct TreeNode* temp = root->left;
            free(root);
            return temp;
        }

        struct TreeNode* temp = minValueNode(root->right);
        root->booking = temp->booking;
        root->right = deleteNode(root->right, temp->booking.name);
    }
    return root;
}
struct TreeNode* deleteLeafNode(struct TreeNode* root, char* name) {
    if (root == NULL) return root;

    if (strcmp(name, root->booking.name) < 0)
        root->left = deleteLeafNode(root->left, name);
    else if (strcmp(name, root->booking.name) > 0)
        root->right = deleteLeafNode(root->right, name);
    else {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        } else {
            printf("Node is not a leaf. Cannot delete.\n");
        }
    }
    return root;
}

void loadData(struct TreeNode** root) {
    FILE* file = fopen("bookingHistory.txt", "r");
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return;
    }
    struct Booking booking;
    while (fscanf(file, "Type: %s\n", booking.type) == 1) {
        fscanf(file, "Name: %s\n", booking.name);
        if (strcmp(booking.type, "shuttle") == 0) {
            fscanf(file, "Destination: %s\n", booking.destination);
        }
        fscanf(file, "Price: $%f\n", &booking.price);
        fscanf(file, "Quantity: %d\n", &booking.quantity);
        fscanf(file, "Date: %02d/%02d/%d\n", &booking.day, &booking.month, &booking.year);
        fscanf(file, "Buyer Name: %s\n", booking.buyer_name);
        if (strcmp(booking.type, "Hotel") != 0) {
            char insuranceStr[4];
            fscanf(file, "Insurance: %s\n", insuranceStr);
            booking.insurance = (strcmp(insuranceStr, "Yes") == 0) ? 1 : 0;
        }
        *root = insert(*root, booking);
    }
    fclose(file);
}

void saveToFile(struct TreeNode* root, FILE* file) {
    if (root != NULL) {
        saveToFile(root->left, file);
        struct Booking booking = root->booking;
        fprintf(file, "Type: %s\n", booking.type);
        fprintf(file, "Name: %s\n", booking.name);
        if (strcmp(booking.type, "shuttle") == 0) {
            fprintf(file, "Destination: %s\n", booking.destination);
        }
        fprintf(file, "Price: $%.2f\n", booking.price);
        fprintf(file, "Quantity: %d\n", booking.quantity);
        fprintf(file, "Date: %02d/%02d/%d\n", booking.day, booking.month, booking.year);
        fprintf(file, "Buyer Name: %s\n", booking.buyer_name);
        if (strcmp(booking.type, "Hotel") != 0) {
            fprintf(file, "Insurance: %s\n", booking.insurance ? "Yes" : "No");
        }
        fprintf(file, "\n");
        saveToFile(root->right, file);
    }
}


void insertData(struct TreeNode* root) {
    FILE* file = fopen("bookingHistory.txt", "w");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    saveToFile(root, file);
    fclose(file);
}

void bookActivity(struct TreeNode** root) {
    struct Booking activityBooking;
    strcpy(activityBooking.type, "Activity");
    printf("Enter activity name: ");
    scanf("%s", activityBooking.name);
    printf("Enter price per person: ");
    scanf("%f", &activityBooking.price);
    printf("Enter number of persons: ");
    scanf("%d", &activityBooking.quantity);
    printf("Enter date (DD MM YYYY): ");
    scanf("%d %d %d", &activityBooking.day, &activityBooking.month, &activityBooking.year);
    printf("Enter buyer name: ");
    scanf("%s", activityBooking.buyer_name);
    printf("Add travel insurance? (0: No, 1: Yes): ");
    scanf("%d", &activityBooking.insurance);

    *root = insert(*root, activityBooking);
    insertData(*root);
}

void pinjamUang(struct TreeNode** root) {
    struct Booking loanBooking;
    strcpy(loanBooking.type, "Loan");
    printf("Enter loan amount: $");
    scanf("%f", &loanBooking.price);
    printf("Enter loan duration (days): ");
    scanf("%d", &loanBooking.quantity);
    printf("Enter date (DD MM YYYY) for loan start: ");
    scanf("%d %d %d", &loanBooking.day, &loanBooking.month, &loanBooking.year);
    printf("Enter borrower name: ");
    scanf("%s", loanBooking.buyer_name);
    printf("Add loan insurance? (0: No, 1: Yes): ");
    scanf("%d", &loanBooking.insurance);

    *root = insert(*root, loanBooking);
    insertData(*root);
}

void rentCar(struct TreeNode** root) {
    struct Booking carBooking;
    strcpy(carBooking.type, "Car");
    printf("Enter car company: ");
    scanf("%s", carBooking.name);
    printf("Enter price per day: ");
    scanf("%f", &carBooking.price);
    printf("Enter number of days: ");
    scanf("%d", &carBooking.quantity);
    printf("Enter date (DD MM YYYY): ");
    scanf("%d %d %d", &carBooking.day, &carBooking.month, &carBooking.year);
    printf("Enter buyer name: ");
    scanf("%s", carBooking.buyer_name);
    printf("Add rent insurance? (0: No, 1: Yes): ");
    scanf("%d", &carBooking.insurance);

    *root = insert(*root, carBooking);
    insertData(*root);
}

void bookShuttle(struct TreeNode** root) {
    struct Booking shuttleBooking;
    strcpy(shuttleBooking.type, "shuttle");
    printf("Enter airport: ");
    scanf("%s", shuttleBooking.name);
    printf("Enter destination: ");
    scanf("%s", shuttleBooking.destination);
    printf("Enter price: ");
    scanf("%f", &shuttleBooking.price);
    printf("Enter quantity: ");
    scanf("%d", &shuttleBooking.quantity);
    printf("Enter date (DD MM YYYY): ");
    scanf("%d %d %d", &shuttleBooking.day, &shuttleBooking.month, &shuttleBooking.year);
    printf("Enter buyer name: ");
    scanf("%s", shuttleBooking.buyer_name);
    printf("Add travel insurance? (0: No, 1: Yes): ");
    scanf("%d", &shuttleBooking.insurance);

    *root = insert(*root, shuttleBooking);
    insertData(*root);
}

void bookTrain(struct TreeNode** root) {
    struct Booking trainBooking;
    strcpy(trainBooking.type, "Train");
    printf("Enter train company: ");
    scanf("%s", trainBooking.name);
    printf("Enter price: ");
    scanf("%f", &trainBooking.price);
    printf("Enter quantity: ");
    scanf("%d", &trainBooking.quantity);
    printf("Enter date (DD MM YYYY): ");
    scanf("%d %d %d", &trainBooking.day, &trainBooking.month, &trainBooking.year);
    printf("Enter buyer name: ");
    scanf("%s", trainBooking.buyer_name);
    printf("Add travel insurance? (0: No, 1: Yes): ");
    scanf("%d", &trainBooking.insurance);

    *root = insert(*root, trainBooking);
    insertData(*root);
}

void bookBus(struct TreeNode** root) {
    struct Booking busBooking;
    strcpy(busBooking.type, "Bus");
    printf("Enter bus company: ");
    scanf("%s", busBooking.name);
    printf("Enter price: ");
    scanf("%f", &busBooking.price);
    printf("Enter quantity: ");
    scanf("%d", &busBooking.quantity);
    printf("Enter date (DD MM YYYY): ");
    scanf("%d %d %d", &busBooking.day, &busBooking.month, &busBooking.year);
    printf("Enter buyer name: ");
    scanf("%s", busBooking.buyer_name);
    printf("Add travel insurance? (0: No, 1: Yes): ");
    scanf("%d", &busBooking.insurance);

    *root = insert(*root, busBooking);
    insertData(*root);
}

void bookHotel(struct TreeNode** root) {
    struct Booking hotelBooking;
    strcpy(hotelBooking.type, "Hotel");
    printf("Enter hotel name: ");
    scanf("%s", hotelBooking.name);
    printf("Enter price per night: ");
    scanf("%f", &hotelBooking.price);
    printf("Enter number of nights: ");
    scanf("%d", &hotelBooking.quantity);
    printf("Enter check-in date (DD MM YYYY): ");
    scanf("%d %d %d", &hotelBooking.day, &hotelBooking.month, &hotelBooking.year);
    printf("Enter buyer name: ");
    scanf("%s", hotelBooking.buyer_name);

    *root = insert(*root, hotelBooking);
    insertData(*root);
}

void bookFlight(struct TreeNode** root) {
    struct Booking flightBooking;
    strcpy(flightBooking.type, "Flight");
    printf("Enter airline: ");
    scanf("%s", flightBooking.name);
    printf("Enter price per ticket: ");
    scanf("%f", &flightBooking.price);
    printf("Enter number of tickets: ");
    scanf("%d", &flightBooking.quantity);
    printf("Enter date (DD MM YYYY): ");
    scanf("%d %d %d", &flightBooking.day, &flightBooking.month, &flightBooking.year);
    printf("Enter buyer name: ");
    scanf("%s", flightBooking.buyer_name);
    printf("Add travel insurance? (0: No, 1: Yes): ");
    scanf("%d", &flightBooking.insurance);

    *root = insert(*root, flightBooking);
    insertData(*root);
}

void printBooking(struct Booking booking) {
    printf("\n");
    printf("Type: %s\n", booking.type);
    printf("Name: %s\n", booking.name);
    if (strcmp(booking.type, "shuttle") == 0) {
        printf("Destination: %s\n", booking.destination);
    }
    printf("Price: $%.2f\n", booking.price);
    printf("Quantity: %d\n", booking.quantity);
    printf("Total: $%.2f\n", booking.price * booking.quantity);
    printf("Date: %02d/%02d/%d\n", booking.day, booking.month, booking.year);
    printf("Buyer Name: %s\n", booking.buyer_name);
    if (strcmp(booking.type, "Hotel") != 0) {
        printf("Insurance: %s\n", booking.insurance ? "Yes" : "No");
    }
}

void inorderTraversal(struct TreeNode* root) {
    if (root != NULL) {
        inorderTraversal(root->left);
        printBooking(root->booking);
        inorderTraversal(root->right);
    }
}

void displayBookingHistory(struct TreeNode** root) {
    inorderTraversal(*root);
}

