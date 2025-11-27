#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Function.h"


int main() {
    struct TreeNode* root = NULL;

    loadData(&root);

    int choice;
    char name[50];

    do {
        printf("\nMenu:\n");
        printf("1. Book Activity\n");
        printf("2. Book Shuttle\n");
        printf("3. Book Train\n");
        printf("4. Book Bus\n");
        printf("5. Book Hotel\n");
        printf("6. Book Flight\n");
        printf("7. Rent Car\n");
        printf("8. Loan\n");
        printf("9. Display Booking History\n");
        printf("10. Search Booking\n");
        printf("11. Delete Booking\n");
        printf("12. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookActivity(&root);
                break;
            case 2:
                bookShuttle(&root);
                break;
            case 3:
                bookTrain(&root);
                break;
            case 4:
                bookBus(&root);
                break;
            case 5:
                bookHotel(&root);
                break;
            case 6:
                bookFlight(&root);
                break;
            case 7:
                rentCar(&root);
                break;
            case 8:
                pinjamUang(&root);
                break;
            case 9:
                displayBookingHistory(&root);
                break;
            case 10:
                printf("Enter the name of the booking to search: ");
                scanf("%s", name);
                struct TreeNode* foundNode = search(root, name);
                if (foundNode != NULL) {
                    printf("Booking found:\n");
                    printBooking(foundNode->booking);
                } else {
                    printf("Booking not found.\n");
                }
                break;
            case 11:
                printf("Enter the name of the booking to delete: ");
                scanf("%s", name);
                root = deleteNode(root, name);
                insertData(root);
                printf("Booking deleted if it existed.\n");
                break;
            case 12:
                printf("Thank you for using Travel Booking System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 12);

    return 0;
}
