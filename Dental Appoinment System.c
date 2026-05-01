#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ================= STRUCTURE =================
// DATA STRUCTURE: Linked List Node
// Each node stores appointment details and a pointer to the next node
struct Appointment {
    int id;                     
    char name[50];              
    int age;                    
    char contact[20];           
    char address[100];          
    char date[15];              
    char time[10];              
    char dentist[50];           
    char service[50];           
    struct Appointment *next;   // Pointer (Linked List connection)
};

// Head pointer (start of Linked List)
struct Appointment *head = NULL;

// ================= STACK =================
// DATA STRUCTURE: Stack (Array-based)
// ALGORITHM: LIFO (Last In, First Out)
// Used for Undo Delete
struct Appointment *stack[100];
int top = -1;

// ================= QUEUE =================
// DATA STRUCTURE: Queue (Array-based)
// ALGORITHM: FIFO (First In, First Out)
// Used for Waiting List
struct Appointment *queue[100];
int front = 0, rear = -1;

// ================= SERVICE MENU =================
// ALGORITHM: Selection (Switch-case decision making)
void showServiceMenu(char service[]) {
    int choice;

    printf("\nSelect Service Category:\n");
    printf("1. Check-up / Diagnostics\n");
    printf("2. Cleaning & Prevention\n");
    printf("3. Restorative\n");
    printf("4. Cosmetic\n");
    printf("5. Orthodontics\n");
    printf("6. Prosthodontics\n");
    printf("7. Surgery\n");
    printf("8. Emergency\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    // Decision-Making Algorithm (Switch-case)
    switch (choice) {
        case 1:
            printf("Examples: Consultation, Oral Exam, X-Ray\n");
            strcpy(service, "Check-up / Diagnostics");
            break;
        case 2:
            printf("Examples: Cleaning, Fluoride, Sealants\n");
            strcpy(service, "Cleaning & Prevention");
            break;
        case 3:
            printf("Examples: Filling, Root Canal, Extraction\n");
            strcpy(service, "Restorative");
            break;
        case 4:
            printf("Examples: Whitening, Veneers, Bonding\n");
            strcpy(service, "Cosmetic");
            break;
        case 5:
            printf("Examples: Braces, Adjustment, Retainers\n");
            strcpy(service, "Orthodontics");
            break;
        case 6:
            printf("Examples: Dentures, Crown, Bridge, Implant\n");
            strcpy(service, "Prosthodontics");
            break;
        case 7:
            printf("Examples: Wisdom Tooth Removal\n");
            strcpy(service, "Surgery");
            break;
        case 8:
            printf("Examples: Toothache Relief, Emergency Care\n");
            strcpy(service, "Emergency");
            break;
        default:
            printf("Invalid choice. Defaulting to Check-up\n");
            strcpy(service, "Check-up");
    }
}

// ================= ADD APPOINTMENT =================
// ALGORITHM: Insertion (Linked List - Head Insertion)
// DATA STRUCTURE: Linked List
void addAppointment() {
    // Dynamic Memory Allocation
    struct Appointment newNode = (struct Appointment)malloc(sizeof(struct Appointment));

    printf("Enter ID: ");
    scanf("%d", &newNode->id);

    printf("Enter Name: ");
    scanf(" %[^\n]", newNode->name);

    printf("Enter Age: ");
    scanf("%d", &newNode->age);

    printf("Enter Contact: ");
    scanf(" %[^\n]", newNode->contact);

    printf("Enter Address: ");
    scanf(" %[^\n]", newNode->address);

    printf("Enter Date: ");
    scanf(" %[^\n]", newNode->date);

    printf("Enter Time: ");
    scanf(" %[^\n]", newNode->time);

    printf("Enter Dentist: ");
    scanf(" %[^\n]", newNode->dentist);

    showServiceMenu(newNode->service);

    // Insert at beginning (O(1))
    newNode->next = head;
    head = newNode;

    printf("Added successfully!\n");
}

// ================= VIEW APPOINTMENTS =================
// ALGORITHM: Traversal (Linear Traversal)
// DATA STRUCTURE: Linked List
void viewAppointments() {
    struct Appointment *temp = head;

    if (temp == NULL) {
        printf("No appointments found.\n");
        return;
    }

    printf("\n--- Appointment List ---\n");

    // Traverse all nodes
    while (temp != NULL) {
        printf("ID: %d\n", temp->id);
        printf("Name: %s\n", temp->name);
        printf("Age: %d\n", temp->age);
        printf("Contact: %s\n", temp->contact);
        printf("Address: %s\n", temp->address);
        printf("Date: %s\n", temp->date);
        printf("Time: %s\n", temp->time);
        printf("Dentist: %s\n", temp->dentist);
        printf("Service: %s\n", temp->service);
        printf("-------------------------\n");

        temp = temp->next;
    }
}

// ================= DELETE APPOINTMENT =================
// ALGORITHM: Linear Search + Deletion (Linked List)
// DATA STRUCTURE: Linked List + Stack
void deleteAppointment() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    struct Appointment *temp = head, *prev = NULL;

    // Linear Search
    while (temp != NULL) {
        if (temp->id == id) {
            // Deletion
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            // Stack Push (Undo feature)
            stack[++top] = temp;

            printf("Deleted (can undo)\n");
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    printf("Not found\n");
}

// ================= UNDO DELETE =================
// ALGORITHM: Stack Pop (LIFO)
// DATA STRUCTURE: Stack + Linked List
void undoDelete() {
    if (top == -1) {
        printf("Nothing to undo\n");
        return;
    }

    // Pop and reinsert
    struct Appointment *temp = stack[top--];
    temp->next = head;
    head = temp;

    printf("Undo successful\n");
}

// ================= QUEUE OPERATIONS =================
// ALGORITHM: Enqueue (FIFO)
// DATA STRUCTURE: Queue
void enqueue() {
    struct Appointment p = (struct Appointment)malloc(sizeof(struct Appointment));

    printf("Enter ID: ");
    scanf("%d", &p->id);

    printf("Enter Name: ");
    scanf(" %[^\n]", p->name);

    // Add to queue
    queue[++rear] = p;

    printf("Added to waiting list\n");
}

// ALGORITHM: Dequeue (FIFO)
// DATA STRUCTURE: Queue
void dequeue() {
    if (front > rear) {
        printf("Queue empty\n");
        return;
    }

    printf("Serving: %s\n", queue[front]->name);
    front++;
}

// ================= MAIN FUNCTION =================
// ALGORITHM: Menu-driven program (Loop + Selection)
int main() {
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Add Appointment\n");
        printf("2. View Appointments\n");
        printf("3. Delete Appointment\n");
        printf("4. Undo Delete\n");
        printf("5. Add to Waiting List\n");
        printf("6. Serve Waiting List\n");
        printf("7. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);

        // Selection Algorithm (Switch-case)
        switch (choice) {
            case 1: addAppointment(); break;
            case 2: viewAppointments(); break;
            case 3: deleteAppointment(); break;
            case 4: undoDelete(); break;
            case 5: enqueue(); break;
            case 6: dequeue(); break;
            case 7: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 7); // Looping Algorithm (Repetition)

    return 0;
}