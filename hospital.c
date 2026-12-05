#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char symptoms[140];
    int priority;
    struct Patient *next;
};

struct HistoryNode {
    struct Patient patient;
    struct HistoryNode *next;
};

struct Patient *head = NULL;#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char symptoms[140];
    int priority;
    struct Patient *next;
};

struct HistoryNode {
    struct Patient patient;
    struct HistoryNode *next;
};

struct Patient *head = NULL;
struct HistoryNode *historyTop = NULL;
int nextPatientId = 1001;
int totalRegistered = 0;
int treatedCount = 0;

void clearInputBuffer(void);
int patientIdExists(int id);
void registerPatient(void);
void insertPatient(struct Patient *newPatient);
void displayQueue(void);
void treatPatient(void);
void searchPatient(void);
void cancelPatient(void);
void pushHistory(struct Patient patient);
void popHistory(void);
void displayHistory(void);
void displayStatistics(void);
void freeQueue(void);
void freeHistory(void);

void clearInputBuffer(void) {
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

int patientIdExists(int id) {
    struct Patient *current = head;

    while (current != NULL) {
        if (current->id == id) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void registerPatient(void) {
    struct Patient *newPatient;

    newPatient = (struct Patient *)malloc(sizeof(struct Patient));
    if (newPatient == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newPatient->next = NULL;

    printf("Patient ID: %d\n", nextPatientId);
    newPatient->id = nextPatientId++;

    printf("Enter patient name: ");
    clearInputBuffer();
    fgets(newPatient->name, sizeof(newPatient->name), stdin);
    newPatient->name[strcspn(newPatient->name, "\n")] = '\0';

    printf("Enter age: ");
    if (scanf("%d", &newPatient->age) != 1) {
        printf("Invalid age.\n");
        clearInputBuffer();
        free(newPatient);
        return;
    }

    printf("Enter symptoms: ");
    clearInputBuffer();
    fgets(newPatient->symptoms, sizeof(newPatient->symptoms), stdin);
    newPatient->symptoms[strcspn(newPatient->symptoms, "\n")] = '\0';

    printf("Enter emergency level (1-Critical, 2-High, 3-Medium, 4-Low): ");
    if (scanf("%d", &newPatient->priority) != 1 ||
        newPatient->priority < 1 || newPatient->priority > 4) {
        printf("Invalid priority.\n");
        clearInputBuffer();
        free(newPatient);
        return;
    }

    totalRegistered++;
    insertPatient(newPatient);
    printf("Patient %d registered successfully.\n", newPatient->id);
}

void insertPatient(struct Patient *newPatient) {
    if (head == NULL || newPatient->priority < head->priority) {
        newPatient->next = head;
        head = newPatient;
        return;
    }

    struct Patient *current = head;

    // Use <= for equal priorities so the new patient is placed after earlier arrivals.
    while (current->next != NULL &&
           current->next->priority <= newPatient->priority) {
        current = current->next;
    }

    newPatient->next = current->next;
    current->next = newPatient;
}

void displayQueue(void) {
    struct Patient *current = head;
    int position = 1;

    if (current == NULL) {
        printf("The emergency queue is empty.\n");
        return;
    }

    printf("\n%-8s %-20s %-5s %-28s %-10s %s\n",
           "ID", "Name", "Age", "Symptoms", "Level", "Position");

    while (current != NULL) {
        printf("%-8d %-20s %-5d %-28s %-10d %d\n",
               current->id, current->name, current->age,
               current->symptoms, current->priority, position);
        current = current->next;
        position++;
    }
}

void treatPatient(void) {
    struct Patient *treated;

    if (head == NULL) {
        printf("No waiting patient to treat.\n");
        return;
    }

    treated = head;
    head = head->next;
    treated->next = NULL;

    pushHistory(*treated);
    treatedCount++;

    printf("Treating patient: %d - %s (Priority %d)\n",
           treated->id, treated->name, treated->priority);

    free(treated);
}

void searchPatient(void) {
    int id;
    struct Patient *current = head;

    printf("Enter patient ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid patient ID.\n");
        clearInputBuffer();
        return;
    }

    while (current != NULL) {
        if (current->id == id) {
            printf("Patient found: ID=%d, Name=%s, Age=%d, Symptoms=%s, Level=%d\n",
                   current->id, current->name, current->age,
                   current->symptoms, current->priority);
            printf("Status: Currently waiting\n");
            return;
        }
        current = current->next;
    }

    printf("Patient ID %d was not found in the waiting queue.\n", id);
}

void cancelPatient(void) {
    int id;
    struct Patient *current = head;
    struct Patient *previous = NULL;

    printf("Enter patient ID to cancel: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid patient ID.\n");
        clearInputBuffer();
        return;
    }

    while (current != NULL && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Patient ID %d was not found.\n", id);
        return;
    }

    if (previous == NULL) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    printf("Registration cancelled for patient %d - %s\n",
           current->id, current->name);
    free(current);
}

void pushHistory(struct Patient patient) {
    struct HistoryNode *newNode;

    newNode = (struct HistoryNode *)malloc(sizeof(struct HistoryNode));
    if (newNode == NULL) {
        printf("Unable to store treatment history.\n");
        return;
    }

    newNode->patient = patient;
    newNode->next = historyTop;
    historyTop = newNode;
}

void popHistory(void) {
    struct HistoryNode *removed;

    if (historyTop == NULL) {
        printf("Treatment history is empty.\n");
        return;
    }

    removed = historyTop;
    historyTop = historyTop->next;

    printf("Removed last history entry: %d - %s\n",
           removed->patient.id, removed->patient.name);
    if (treatedCount > 0) {
        treatedCount--;
    }
    free(removed);
}

void displayHistory(void) {
    struct HistoryNode *current = historyTop;

    if (current == NULL) {
        printf("Treatment history is empty.\n");
        return;
    }

    printf("\nLatest treatment first:\n");
    while (current != NULL) {
        printf("%d - %s, Age %d, Symptoms %s, Emergency level %d\n",
               current->patient.id,
               current->patient.name,
               current->patient.age,
               current->patient.symptoms,
               current->patient.priority);
        current = current->next;
    }
}

void displayStatistics(void) {
    struct Patient *current = head;
    int waiting = 0;
    int critical = 0;
    int high = 0;
    int medium = 0;
    int low = 0;

    while (current != NULL) {
        waiting++;

        if (current->priority == 1) critical++;
        else if (current->priority == 2) high++;
        else if (current->priority == 3) medium++;
        else if (current->priority == 4) low++;

        current = current->next;
    }

    int treated = treatedCount;

    printf("\nHospital Statistics\n");
    printf("Total registered: %d\n", totalRegistered);
    printf("Currently waiting: %d\n", waiting);
    printf("Patients treated: %d\n", treated);
    printf("Critical waiting: %d\n", critical);
    printf("High waiting: %d\n", high);
    printf("Medium waiting: %d\n", medium);
    printf("Low waiting: %d\n", low);
}

void freeQueue(void) {
    struct Patient *current = head;

    while (current != NULL) {
        struct Patient *next = current->next;
        free(current);
        current = next;
    }
    head = NULL;
}

void freeHistory(void) {
    struct HistoryNode *current = historyTop;

    while (current != NULL) {
        struct HistoryNode *next = current->next;
        free(current);
        current = next;
    }
    historyTop = NULL;
}

int main(void) {
    int choice;

    do {
        printf("\nSMART HOSPITAL EMERGENCY QUEUE\n");
        printf("1. Register New Patient\n");
        printf("2. View Emergency Queue\n");
        printf("3. Treat Next Patient\n");
        printf("4. Search Patient\n");
        printf("5. Cancel Patient Registration\n");
        printf("6. View Treatment History\n");
        printf("7. Undo Last History Entry\n");
        printf("8. Display Hospital Statistics\n");
        printf("9. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid menu choice.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                registerPatient();
                break;
            case 2:
                displayQueue();
                break;
            case 3:
                treatPatient();
                break;
            case 4:
                searchPatient();
                break;
            case 5:
                cancelPatient();
                break;
            case 6:
                displayHistory();
                break;
            case 7:
                popHistory();
                break;
            case 8:
                displayStatistics();
                break;
            case 9:
                printf("Exiting Smart Hospital system.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 9);

    freeQueue();
    freeHistory();
    return 0;
}

struct HistoryNode *historyTop = NULL;
int nextPatientId = 1001;
int totalRegistered = 0;
int treatedCount = 0;

void clearInputBuffer(void);
int patientIdExists(int id);
void registerPatient(void);
void insertPatient(struct Patient *newPatient);
void displayQueue(void);
void treatPatient(void);
void searchPatient(void);
void cancelPatient(void);
void pushHistory(struct Patient patient);
void popHistory(void);
void displayHistory(void);
void displayStatistics(void);
void freeQueue(void);
void freeHistory(void);

void clearInputBuffer(void) {
    int character;
    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

int patientIdExists(int id) {
    struct Patient *current = head;

    while (current != NULL) {
        if (current->id == id) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void registerPatient(void) {
    struct Patient *newPatient;

    newPatient = (struct Patient *)malloc(sizeof(struct Patient));
    if (newPatient == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    newPatient->next = NULL;

    printf("Patient ID: %d\n", nextPatientId);
    newPatient->id = nextPatientId++;

    printf("Enter patient name: ");
    clearInputBuffer();
    fgets(newPatient->name, sizeof(newPatient->name), stdin);
    newPatient->name[strcspn(newPatient->name, "\n")] = '\0';

    printf("Enter age: ");
    if (scanf("%d", &newPatient->age) != 1) {
        printf("Invalid age.\n");
        clearInputBuffer();
        free(newPatient);
        return;
    }

    printf("Enter symptoms: ");
    clearInputBuffer();
    fgets(newPatient->symptoms, sizeof(newPatient->symptoms), stdin);
    newPatient->symptoms[strcspn(newPatient->symptoms, "\n")] = '\0';

    printf("Enter emergency level (1-Critical, 2-High, 3-Medium, 4-Low): ");
    if (scanf("%d", &newPatient->priority) != 1 ||
        newPatient->priority < 1 || newPatient->priority > 4) {
        printf("Invalid priority.\n");
        clearInputBuffer();
        free(newPatient);
        return;
    }

    totalRegistered++;
    insertPatient(newPatient);
    printf("Patient %d registered successfully.\n", newPatient->id);
}

void insertPatient(struct Patient *newPatient) {
    if (head == NULL || newPatient->priority < head->priority) {
        newPatient->next = head;
        head = newPatient;
        return;
    }

    struct Patient *current = head;

    // Use <= for equal priorities so the new patient is placed after earlier arrivals.
    while (current->next != NULL &&
           current->next->priority <= newPatient->priority) {
        current = current->next;
    }

    newPatient->next = current->next;
    current->next = newPatient;
}

void displayQueue(void) {
    struct Patient *current = head;
    int position = 1;

    if (current == NULL) {
        printf("The emergency queue is empty.\n");
        return;
    }

    printf("\n%-8s %-20s %-5s %-28s %-10s %s\n",
           "ID", "Name", "Age", "Symptoms", "Level", "Position");

    while (current != NULL) {
        printf("%-8d %-20s %-5d %-28s %-10d %d\n",
               current->id, current->name, current->age,
               current->symptoms, current->priority, position);
        current = current->next;
        position++;
    }
}

void treatPatient(void) {
    struct Patient *treated;

    if (head == NULL) {
        printf("No waiting patient to treat.\n");
        return;
    }

    treated = head;
    head = head->next;
    treated->next = NULL;

    pushHistory(*treated);
    treatedCount++;

    printf("Treating patient: %d - %s (Priority %d)\n",
           treated->id, treated->name, treated->priority);

    free(treated);
}

void searchPatient(void) {
    int id;
    struct Patient *current = head;

    printf("Enter patient ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid patient ID.\n");
        clearInputBuffer();
        return;
    }

    while (current != NULL) {
        if (current->id == id) {
            printf("Patient found: ID=%d, Name=%s, Age=%d, Symptoms=%s, Level=%d\n",
                   current->id, current->name, current->age,
                   current->symptoms, current->priority);
            printf("Status: Currently waiting\n");
            return;
        }
        current = current->next;
    }

    printf("Patient ID %d was not found in the waiting queue.\n", id);
}

void cancelPatient(void) {
    int id;
    struct Patient *current = head;
    struct Patient *previous = NULL;

    printf("Enter patient ID to cancel: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid patient ID.\n");
        clearInputBuffer();
        return;
    }

    while (current != NULL && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Patient ID %d was not found.\n", id);
        return;
    }

    if (previous == NULL) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    printf("Registration cancelled for patient %d - %s\n",
           current->id, current->name);
    free(current);
}

void pushHistory(struct Patient patient) {
    struct HistoryNode *newNode;

    newNode = (struct HistoryNode *)malloc(sizeof(struct HistoryNode));
    if (newNode == NULL) {
        printf("Unable to store treatment history.\n");
        return;
    }

    newNode->patient = patient;
    newNode->next = historyTop;
    historyTop = newNode;
}

void popHistory(void) {
    struct HistoryNode *removed;

    if (historyTop == NULL) {
        printf("Treatment history is empty.\n");
        return;
    }

    removed = historyTop;
    historyTop = historyTop->next;

    printf("Removed last history entry: %d - %s\n",
           removed->patient.id, removed->patient.name);
    if (treatedCount > 0) {
        treatedCount--;
    }
    free(removed);
}

void displayHistory(void) {
    struct HistoryNode *current = historyTop;

    if (current == NULL) {
        printf("Treatment history is empty.\n");
        return;
    }

    printf("\nLatest treatment first:\n");
    while (current != NULL) {
        printf("%d - %s, Age %d, Symptoms %s, Emergency level %d\n",
               current->patient.id,
               current->patient.name,
               current->patient.age,
               current->patient.symptoms,
               current->patient.priority);
        current = current->next;
    }
}

void displayStatistics(void) {
    struct Patient *current = head;
    int waiting = 0;
    int critical = 0;
    int high = 0;
    int medium = 0;
    int low = 0;

    while (current != NULL) {
        waiting++;

        if (current->priority == 1) critical++;
        else if (current->priority == 2) high++;
        else if (current->priority == 3) medium++;
        else if (current->priority == 4) low++;

        current = current->next;
    }

    int treated = treatedCount;

    printf("\nHospital Statistics\n");
    printf("Total registered: %d\n", totalRegistered);
    printf("Currently waiting: %d\n", waiting);
    printf("Patients treated: %d\n", treated);
    printf("Critical waiting: %d\n", critical);
    printf("High waiting: %d\n", high);
    printf("Medium waiting: %d\n", medium);
    printf("Low waiting: %d\n", low);
}

void freeQueue(void) {
    struct Patient *current = head;

    while (current != NULL) {
        struct Patient *next = current->next;
        free(current);
        current = next;
    }
    head = NULL;
}

void freeHistory(void) {
    struct HistoryNode *current = historyTop;

    while (current != NULL) {
        struct HistoryNode *next = current->next;
        free(current);
        current = next;
    }
    historyTop = NULL;
}

int main(void) {
    int choice;

    do {
        printf("\nSMART HOSPITAL EMERGENCY QUEUE\n");
        printf("1. Register New Patient\n");
        printf("2. View Emergency Queue\n");
        printf("3. Treat Next Patient\n");
        printf("4. Search Patient\n");
        printf("5. Cancel Patient Registration\n");
        printf("6. View Treatment History\n");
        printf("7. Undo Last History Entry\n");
        printf("8. Display Hospital Statistics\n");
        printf("9. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid menu choice.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                registerPatient();
                break;
            case 2:
                displayQueue();
                break;
            case 3:
                treatPatient();
                break;
            case 4:
                searchPatient();
                break;
            case 5:
                cancelPatient();
                break;
            case 6:
                displayHistory();
                break;
            case 7:
                popHistory();
                break;
            case 8:
                displayStatistics();
                break;
            case 9:
                printf("Exiting Smart Hospital system.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 9);

    freeQueue();
    freeHistory();
    return 0;
}
