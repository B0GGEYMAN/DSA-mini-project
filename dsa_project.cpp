#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int NAME_SIZE = 100; // 99 characters and the '\0' that ends the text

struct Customer {
    int id;
    char name[NAME_SIZE];
    struct Customer* next;
};

struct Customer* front = NULL;
struct Customer* rear = NULL;

void enqueue(int id, char* name) {
    struct Customer* newCustomer = (struct Customer*)malloc(sizeof(struct Customer));
    if (newCustomer == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    newCustomer->id = id;
    strcpy(newCustomer->name, name);
    newCustomer->next = NULL;

    if (rear == NULL) {
        front = newCustomer;  
        rear = newCustomer;
    } else {
        rear->next = newCustomer;  
        rear = newCustomer;
    }
    printf("Customer added: %s (ID: %d)\n", name, id);
}

void dequeue() {
    if (front == NULL) {
        printf("No customers in the queue.\n");
        return;
    }
    
    struct Customer* temp = front;
    printf("Serving customer: %s (ID: %d)\n", temp->name, temp->id);
    front = front->next;

    if (front == NULL) {
        rear = NULL; 
    }
    free(temp);
}

void displayQueue() {
    if (front == NULL) {
        printf("No customers in the queue.\n");
        return;
    }
    struct Customer* temp = front;
    printf("Current queue of customers:\n");
    while (temp != NULL) {
        printf("Customer ID: %d, Name: %s\n", temp->id, temp->name);
        temp = temp->next;
    }
}

// Frees the customers who are still waiting when the program closes.
void clearQueue() {
    while (front != NULL) {
        struct Customer* temp = front;
        front = front->next;
        free(temp);
    }
    rear = NULL;
}

// Reads one whole line into text, without the spaces in front of it.
// Characters that do not fit are read but not stored, so they cannot
// overflow text or be taken as the next answer.
// Returns false when there is no more input.
bool readLine(char* text, int size) {
    int length = 0;
    int c = getchar();
    while (c == ' ' || c == '\t') {
        c = getchar();
    }
    while (c != '\n' && c != EOF) {
        if (length < size - 1) {
            text[length] = c;
            length++;
        }
        c = getchar();
    }
    text[length] = '\0';
    return length > 0 || c != EOF;
}

// Returns the number in text, or 0 if text is not a whole number from 1 to 999999999.
// %9d reads at most 9 digits, which always fit in an int. The %c finds a
// character only if something is left after the number, as in "5x".
int toNumber(const char* text) {
    int number;
    char extra;
    if (sscanf(text, "%9d %c", &number, &extra) != 1 || number < 1) {
        return 0;
    }
    return number;
}

int main() {
    int choice, id;
    char line[NAME_SIZE];

    do {
        printf("\nSimple Banking System:");
        printf("\n1. Add Customer");
        printf("\n2. Serve Customer");
        printf("\n3. Display Queue");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        if (readLine(line, NAME_SIZE)) {
            choice = toNumber(line);
        } else {
            choice = 4; // no more input, so exit
        }

        switch (choice) {
            case 1:
                printf("Enter Customer ID: ");
                readLine(line, NAME_SIZE);
                id = toNumber(line);
                if (id == 0) {
                    printf("Invalid ID. Use a whole number from 1 to 999999999.\n");
                    break;
                }
                printf("Enter Customer Name: ");
                readLine(line, NAME_SIZE);
                if (line[0] == '\0') {
                    printf("Name cannot be empty.\n");
                    break;
                }
                enqueue(id, line);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                displayQueue();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 4);

    clearQueue();

    return 0;
}

