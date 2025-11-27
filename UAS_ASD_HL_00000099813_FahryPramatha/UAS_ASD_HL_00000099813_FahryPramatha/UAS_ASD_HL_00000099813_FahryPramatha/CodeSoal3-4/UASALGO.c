#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "a.h"

int main() {
    struct TreeNode* root = NULL;
    struct Heap* heap = createHeap(100);

    bubbleSort(heap);
    loadFromFile(&root, heap, "bookingHistory.txt");
    int choice;
    do {
        printf("\nBooking System Menu\n");
        printf("1. Book Activity\n");
        printf("2. Loan Money\n");
        printf("3. Rent Car\n");
        printf("4. Book Shuttle\n");
        printf("5. Book Train\n");
        printf("6. Book Bus\n");
        printf("7. Book Hotel\n");
        printf("8. Book Flight\n");
        printf("9. Display Booking History\n");
        printf("10. Delete Booking\n");
        printf("11. Search Booking\n");
        printf("12. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookActivity(&root, heap);
                saveToFile(heap, "bookings.txt");
                break;
            case 2:
                loanMoney(&root, heap);
                saveToFile(heap, "bookings.txt");
                break;
            case 3:
                rentCar(&root, heap);
                saveToFile(heap, "bookings.txt");
                break;
            case 4:
                bookShuttle(&root, heap);
                saveToFile(heap, "bookings.txt");
                break;
            case 5:
                bookTrain(&root, heap);
                saveToFile(heap, "bookings.txt");
                break;
            case 6:
                bookBus(&root, heap);
                saveToFile(heap, "bookings.txt");
                break;
            case 7:
                bookHotel(&root, heap);
                saveToFile(heap, "bookings.txt");
                break;
            case 8:
                bookFlight(&root, heap);
                saveToFile(heap, "bookings.txt");
                break;
            case 9:
                printf("Heap sebelum sorting:\n");
                printHeap(heap);
                printf("\nHeap setelah Bubble Sort:\n");
                bubbleSort(heap);
                printHeap(heap);
                printf("\nHeap setelah Insertion Sort:\n");
                insertionSort(heap);
                printHeap(heap);
                break;
            case 10: {
                char name[50];
                printf("Enter the name of the booking to delete: ");
                scanf("%s", name);
                deleteBookingFromBSTAndHeap(&root, heap, name);
                saveToFile(heap, "bookings.txt");
                break;
            }
            case 11: {
                char name[50];
                printf("Enter booking name to search: ");
                scanf("%s", name);

                int binaryIndex = binarySearch(heap, name);
                int interpolationIndex = interpolationSearch(heap, name);

                if (binaryIndex == -1 && interpolationIndex == -1) {
                    printf("Booking not found\n");
                } else {
                    if (binaryIndex != -1) {
                        printf("Booking found using binary search:\n");
                        printBooking(heap->arr[binaryIndex].booking);
                    }

                    if (interpolationIndex != -1) {
                        printf("Booking found using interpolation search:\n");
                        printBooking(heap->arr[interpolationIndex].booking);
                    }
                }

                break;
            }
            case 12:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 12);

    saveToFile(heap, "bookingHistory.txt");
    free(heap->arr);
    free(heap);
    return 0;
}