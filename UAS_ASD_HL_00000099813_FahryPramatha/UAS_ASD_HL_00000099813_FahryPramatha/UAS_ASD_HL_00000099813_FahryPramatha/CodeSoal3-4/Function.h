#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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

struct HeapNode {
    struct Booking booking;
    int index;
};

struct Heap {
    struct HeapNode* arr;
    int size;
    int capacity;
};

struct TreeNode {
    struct Booking booking;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct Heap* createHeap(int capacity) {
    struct Heap* heap = (struct Heap*)malloc(sizeof(struct Heap));
    heap->arr = (struct HeapNode*)malloc(capacity * sizeof(struct HeapNode));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

struct TreeNode* createNode(struct Booking booking) {
    struct TreeNode* newNode = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    newNode->booking = booking;
    newNode->left = newNode->right = NULL;
    return newNode;
}

void swapBookings(struct Booking* a, struct Booking* b) {
    struct Booking temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(struct Heap* heap) {
    int i, j;
    for (i = 0; i < heap->size - 1; i++) {
        for (j = 0; j < heap->size - i - 1; j++) {
            if (strcmp(heap->arr[j].booking.name, heap->arr[j + 1].booking.name) < 0) {
                swapBookings(&heap->arr[j].booking, &heap->arr[j + 1].booking);
            }
        }
    }
}

void insertionSort(struct Heap* heap) {
    int i, j;
    struct Booking key;
    for (i = 1; i < heap->size; i++) {
        key = heap->arr[i].booking;
        j = i - 1;
        while (j >= 0 && strcmp(heap->arr[j].booking.name, key.name) > 0) {
            heap->arr[j + 1].booking = heap->arr[j].booking;
            j--;
        }
        heap->arr[j + 1].booking = key;
    }
}

// Binary Search 
int binarySearch(struct Heap* heap, char* name) {
    char lowercaseName[50];
    strcpy(lowercaseName, name);
    for (int i = 0; lowercaseName[i]; i++) {
        lowercaseName[i] = tolower(lowercaseName[i]);
    }

    int left = 0, right = heap->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        char lowercaseBookingName[50];
        strcpy(lowercaseBookingName, heap->arr[mid].booking.name);
        for (int i = 0; lowercaseBookingName[i]; i++) {
            lowercaseBookingName[i] = tolower(lowercaseBookingName[i]);
        }
        int cmp = strcmp(lowercaseName, lowercaseBookingName);
        if (cmp == 0)
            return mid;
        else if (cmp < 0)
            right = mid - 1;
        else
            left = mid + 1;
    }
    return -1;
}

// Interpolation Search 
int interpolationSearch(struct Heap* heap, char* name) {
    char lowercaseName[50];
    strcpy(lowercaseName, name);
    for (int i = 0; lowercaseName[i]; i++) {
        lowercaseName[i] = tolower(lowercaseName[i]);
    }

    int left = 0, right = heap->size - 1;
    while (left <= right) {
        int cmp1 = strcmp(lowercaseName, heap->arr[left].booking.name);
        int cmp2 = strcmp(lowercaseName, heap->arr[right].booking.name);
        if (cmp1 == 0)
            return left;
        if (cmp2 == 0)
            return right;
        if (cmp1 < 0 || cmp2 > 0)
            return -1;

        int pos = left + (((double)(right - left) / (strcmp(heap->arr[right].booking.name, heap->arr[left].booking.name))) * (cmp1));
        char lowercaseBookingName[50];
        strcpy(lowercaseBookingName, heap->arr[pos].booking.name);
        for (int i = 0; lowercaseBookingName[i]; i++) {
            lowercaseBookingName[i] = tolower(lowercaseBookingName[i]);
        }
        int cmp = strcmp(lowercaseName, lowercaseBookingName);
        if (cmp == 0)
            return pos;
        else if (cmp < 0)
            right = pos - 1;
        else
            left = pos + 1;
    }
    return -1;
}

void heapify(struct Heap* heap, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < heap->size && strcmp(heap->arr[left].booking.name, heap->arr[largest].booking.name) > 0)
        largest = left;

    if (right < heap->size && strcmp(heap->arr[right].booking.name, heap->arr[largest].booking.name) > 0)
        largest = right;

    if (largest != i) {
        swapBookings(&heap->arr[i].booking, &heap->arr[largest].booking);
        int temp = heap->arr[i].index;
        heap->arr[i].index = heap->arr[largest].index;
        heap->arr[largest].index = temp;
        heapify(heap, largest);
    }
}

void buildHeap(struct Heap* heap) {
    for (int i = (heap->size - 1) / 2; i >= 0; i--)
        heapify(heap, i);
}

void insertHeap(struct Heap* heap, struct Booking booking) {
    if (heap->size == heap->capacity) {
        printf("Error: Heap is full\n");
        return;
    }

    heap->arr[heap->size].booking = booking;
    heap->arr[heap->size].index = heap->size;
    heap->size++;
    buildHeap(heap);
}

struct Booking getMax(struct Heap* heap) {
    return heap->arr[0].booking;
}

struct Booking extractMax(struct Heap* heap) {
    if (heap->size == 0) {
        printf("Error: Heap is empty\n");
        struct Booking emptyBooking = { 0 };
        return emptyBooking;
    }

    struct Booking max = heap->arr[0].booking;
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size--;
    heapify(heap, 0);
    return max;
}

void deleteBooking(struct Heap* heap, char* name) {
    int i;
    for (i = 0; i < heap->size; i++) {
        if (strcmp(heap->arr[i].booking.name, name) == 0)
            break;
    }

    if (i == heap->size) {
        printf("Booking not found\n");
        return;
    }

    swapBookings(&heap->arr[i].booking, &heap->arr[heap->size - 1].booking);
    heap->size--;
    heapify(heap, i);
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

void printHeap(struct Heap* heap) {
    for (int i = 0; i < heap->size; i++) {
        printBooking(heap->arr[i].booking);
    }
}

int countNodes(struct TreeNode* root) {
    if (root == NULL)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

void inorderToArray(struct TreeNode* root, struct Booking* arr, int* i) {
    if (root != NULL) {
        inorderToArray(root->left, arr, i);
        arr[(*i)++] = root->booking;
        inorderToArray(root->right, arr, i);
    }
}

struct Heap* convertBSTToHeap(struct TreeNode* root) {
    int size = countNodes(root);
    struct Booking* arr = (struct Booking*)malloc(size * sizeof(struct Booking));
    int i = 0;
    inorderToArray(root, arr, &i);

    struct Heap* heap = createHeap(size);
    for (int j = 0; j < size; j++) {
        insertHeap(heap, arr[j]);
    }

    free(arr);
    return heap;
}

struct TreeNode* search(struct TreeNode* root, char* name) {
    if (root == NULL || strcmp(root->booking.name, name) == 0)
        return root;
    if (strcmp(name, root->booking.name) < 0)
        return search(root->left, name);
    return search(root->right, name);
}

struct TreeNode* insertBST(struct TreeNode* node, struct Booking booking) {
    if (node == NULL) return createNode(booking);
    if (strcmp(booking.name, node->booking.name) < 0)
        node->left = insertBST(node->left, booking);
    else if (strcmp(booking.name, node->booking.name) > 0)
        node->right = insertBST(node->right, booking);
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
    } else {
      struct TreeNode* temp = minValueNode(root->right);
      root->booking = temp->booking;

      root->right = deleteNode(root->right, temp->booking.name);
    }
  }
  return root;
}

void deleteBookingFromBSTAndHeap(struct TreeNode** root, struct Heap* heap, char* name) {
    *root = deleteNode(*root, name);
    deleteBooking(heap, name);
}

void saveToFile(struct Heap* heap, const char* bookingHistory) {
    FILE* file = fopen(bookingHistory, "w"); 
    if (file == NULL) {
        printf("Error: Cannot open file\n");
        return;
    }

    for (int i = 0; i < heap->size; i++) {
        struct Booking* booking = &heap->arr[i].booking;
        fprintf(file, "%s,%s,%s,%s,%.2f,%d,%d,%d,%d,%d\n",
                booking->type, booking->name, booking->buyer_name,
                booking->destination, booking->price, booking->quantity,
                booking->day, booking->month, booking->year, booking->insurance);
    }

    fclose(file);
}

void loadFromFile(struct TreeNode** root, struct Heap* heap, const char* bookingHistory) {
    FILE* file = fopen(bookingHistory, "r"); 
    if (file == NULL) {
        printf("Error: Cannot open file\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        struct Booking booking;
        sscanf(line, "%[^,],%[^,],%[^,],%[^,],%f,%d,%d,%d,%d,%d",
               booking.type, booking.name, booking.buyer_name,
               booking.destination, &booking.price, &booking.quantity,
               &booking.day, &booking.month, &booking.year, &booking.insurance);
        *root = insertBST(*root, booking);
        insertHeap(heap, booking);
    }

    fclose(file);
}


void bookActivity(struct TreeNode** root, struct Heap* heap) {
    struct Booking booking;
    strcpy(booking.type, "Activity");
    printf("Enter booking name: ");
    scanf("%s", booking.name);
    printf("Enter buyer name: ");
    scanf("%s", booking.buyer_name);
    printf("Enter destination: ");
    scanf("%s", booking.destination);
    printf("Enter price: ");
    scanf("%f", &booking.price);
    printf("Enter quantity: ");
    scanf("%d", &booking.quantity);
    printf("Enter date (dd mm yyyy): ");
    scanf("%d %d %d", &booking.day, &booking.month, &booking.year);
    printf("Enter insurance (1 for Yes, 0 for No): ");
    scanf("%d", &booking.insurance);

    *root = insertBST(*root, booking);
    insertHeap(heap, booking);
}

void loanMoney(struct TreeNode** root, struct Heap* heap) {
    struct Booking booking;
    strcpy(booking.type, "Loan");
    printf("Enter loan name: ");
    scanf("%s", booking.name);
    printf("Enter borrower name: ");
    scanf("%s", booking.buyer_name);
    printf("Enter loan amount: ");
    scanf("%f", &booking.price);
    printf("Enter quantity: ");
    scanf("%d", &booking.quantity);
    printf("Enter date (dd mm yyyy): ");
    scanf("%d %d %d", &booking.day, &booking.month, &booking.year);
    booking.insurance = 0; // Loans typically don't have insurance

    *root = insertBST(*root, booking);
    insertHeap(heap, booking);
}

void rentCar(struct TreeNode** root, struct Heap* heap) {
    struct Booking booking;
    strcpy(booking.type, "Car Rental");
    printf("Enter rental name: ");
    scanf("%s", booking.name);
    printf("Enter renter name: ");
    scanf("%s", booking.buyer_name);
    printf("Enter destination: ");
    scanf("%s", booking.destination);
    printf("Enter price: ");
    scanf("%f", &booking.price);
    printf("Enter quantity: ");
    scanf("%d", &booking.quantity);
    printf("Enter date (dd mm yyyy): ");
    scanf("%d %d %d", &booking.day, &booking.month, &booking.year);
    printf("Enter insurance (1 for Yes, 0 for No): ");
    scanf("%d", &booking.insurance);

    *root = insertBST(*root, booking);
    insertHeap(heap, booking);
}

void bookShuttle(struct TreeNode** root, struct Heap* heap) {
    struct Booking booking;
    strcpy(booking.type, "Shuttle");
    printf("Enter booking name: ");
    scanf("%s", booking.name);
    printf("Enter buyer name: ");
    scanf("%s", booking.buyer_name);
    printf("Enter destination: ");
    scanf("%s", booking.destination);
    printf("Enter price: ");
    scanf("%f", &booking.price);
    printf("Enter quantity: ");
    scanf("%d", &booking.quantity);
    printf("Enter date (dd mm yyyy): ");
    scanf("%d %d %d", &booking.day, &booking.month, &booking.year);
    printf("Enter insurance (1 for Yes, 0 for No): ");
    scanf("%d", &booking.insurance);

    *root = insertBST(*root, booking);
    insertHeap(heap, booking);
}

void bookTrain(struct TreeNode** root, struct Heap* heap) {
    struct Booking booking;
    strcpy(booking.type, "Train");
    printf("Enter booking name: ");
    scanf("%s", booking.name);
    printf("Enter buyer name: ");
    scanf("%s", booking.buyer_name);
    printf("Enter destination: ");
    scanf("%s", booking.destination);
    printf("Enter price: ");
    scanf("%f", &booking.price);
    printf("Enter quantity: ");
    scanf("%d", &booking.quantity);
    printf("Enter date (dd mm yyyy): ");
    scanf("%d %d %d", &booking.day, &booking.month, &booking.year);
    printf("Enter insurance (1 for Yes, 0 for No): ");
    scanf("%d", &booking.insurance);

    *root = insertBST(*root, booking);
    insertHeap(heap, booking);
}

void bookBus(struct TreeNode** root, struct Heap* heap) {
    struct Booking booking;
    strcpy(booking.type, "Bus");
    printf("Enter booking name: ");
    scanf("%s", booking.name);
    printf("Enter buyer name: ");
    scanf("%s", booking.buyer_name);
    printf("Enter destination: ");
    scanf("%s", booking.destination);
    printf("Enter price: ");
    scanf("%f", &booking.price);
    printf("Enter quantity: ");
    scanf("%d", &booking.quantity);
    printf("Enter date (dd mm yyyy): ");
    scanf("%d %d %d", &booking.day, &booking.month, &booking.year);
    printf("Enter insurance (1 for Yes, 0 for No): ");
    scanf("%d", &booking.insurance);

    *root = insertBST(*root, booking);
    insertHeap(heap, booking);
}

void bookHotel(struct TreeNode** root, struct Heap* heap) {
    struct Booking booking;
    strcpy(booking.type, "Hotel");
    printf("Enter booking name: ");
    scanf("%s", booking.name);
    printf("Enter buyer name: ");
    scanf("%s", booking.buyer_name);
    printf("Enter destination: ");
    scanf("%s", booking.destination);
    printf("Enter price: ");
    scanf("%f", &booking.price);
    printf("Enter quantity: ");
    scanf("%d", &booking.quantity);
    printf("Enter date (dd mm yyyy): ");
    scanf("%d %d %d", &booking.day, &booking.month, &booking.year);
    booking.insurance = 0; // Hotels typically don't have insurance

    *root = insertBST(*root, booking);
    insertHeap(heap, booking);
}

void bookFlight(struct TreeNode** root, struct Heap* heap) {
    struct Booking booking;
    strcpy(booking.type, "Flight");
    printf("Enter booking name: ");
    scanf("%s", booking.name);
    printf("Enter buyer name: ");
    scanf("%s", booking.buyer_name);
    printf("Enter destination: ");
    scanf("%s", booking.destination);
    printf("Enter price: ");
    scanf("%f", &booking.price);
    printf("Enter quantity: ");
    scanf("%d", &booking.quantity);
    printf("Enter date (dd mm yyyy): ");
    scanf("%d %d %d", &booking.day, &booking.month, &booking.year);
    printf("Enter insurance (1 for Yes, 0 for No): ");
    scanf("%d", &booking.insurance);

    *root = insertBST(*root, booking);
    insertHeap(heap, booking);
}
