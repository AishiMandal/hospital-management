#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DOCTOR_FILE "doctors.txt"
#define PATIENT_FILE "patients.txt"

struct Doctor {
    int id;
    char name[50];
    char specialization[50]; 
    struct Doctor* next;
};

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50]; 
    struct Patient* next;
};

struct Doctor* docHead = NULL;
struct Patient* patHead = NULL;

void loadDoctors();
void loadPatients();
void saveDoctors();
void savePatients();

void addDoctor();
void displayDoctors();
void deleteDoctor(); 

void admitPatient();
void displayPatients();
void dischargePatient();
void getDoctorForDisease(char* disease, char* buffer);

void clearMemory();

int main() {
    int choice;
  
    
    loadDoctors();
    loadPatients();

    while (1) {
        printf("\n====== HOSPITAL MANAGEMENT SYSTEM ======\n");
        printf("--- Doctor Management ---\n");
        printf("1. Register New Doctor\n");
        printf("2. View All Doctors\n");
        printf("3. Delete Doctor\n");
        printf("\n--- Patient Management ---\n");
        printf("4. Admit New Patient\n"); 
        printf("5. View Patients (With Assigned Doctors)\n"); 
        printf("6. Discharge Patient\n"); 
        printf("\n--- System ---\n");
        printf("7. Exit\n"); 
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addDoctor(); break;
            case 2: displayDoctors(); break;
            case 3: deleteDoctor(); break; 
            case 4: admitPatient(); break;
            case 5: displayPatients(); break;
            case 6: dischargePatient(); break;
            case 7:
                clearMemory();
                printf("System shutting down...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void loadDoctors() {
    FILE* file = fopen(DOCTOR_FILE, "r");
    if (!file) return; 

    struct Doctor* newNode;
    while (1) {
        newNode = (struct Doctor*) malloc(sizeof(struct Doctor));
       
        if (fscanf(file, "%d,%49[^,],%49[^\n]\n", &newNode->id, newNode->name, newNode->specialization) != 3) {
            free(newNode);
            break; 
        }
        newNode->next = NULL;
        if (docHead == NULL) docHead = newNode;
        else {
            struct Doctor* temp = docHead;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newNode;
        }
    }
    fclose(file);
}

void loadPatients() {
    FILE* file = fopen(PATIENT_FILE, "r");
    if (!file) return; 

    struct Patient* newNode;
    while (1) {
        newNode = (struct Patient*) malloc(sizeof(struct Patient));
        if (fscanf(file, "%d,%49[^,],%d,%49[^\n]\n", &newNode->id, newNode->name, &newNode->age, newNode->disease) != 4) {
            free(newNode);
            break;
        }
        newNode->next = NULL;
        if (patHead == NULL) patHead = newNode;
        else {
            struct Patient* temp = patHead;
            while (temp->next != NULL) temp = temp->next;
            temp->next = newNode;
        }
    }
    fclose(file);
}

void saveDoctors() {
    FILE* file = fopen(DOCTOR_FILE, "w");
    if (!file) {
        printf("Error: Could not open file to save doctors!\n");
        return;
    }
    struct Doctor* temp = docHead;
    while (temp != NULL) {
        fprintf(file, "%d,%s,%s\n", temp->id, temp->name, temp->specialization);
        temp = temp->next;
    }
    fclose(file);
   
}

void savePatients() {
    FILE* file = fopen(PATIENT_FILE, "w");
    if (!file) {
        printf("Error: Could not open file to save patients!\n");
        return;
    }
    struct Patient* temp = patHead;
    while (temp != NULL) {
        fprintf(file, "%d,%s,%d,%s\n", temp->id, temp->name, temp->age, temp->disease);
        temp = temp->next;
    }
    fclose(file);
 
}

void addDoctor() {
    struct Doctor* newNode = (struct Doctor*) malloc(sizeof(struct Doctor));
    printf("Enter Doctor ID: ");
    scanf("%d", &newNode->id);
    getchar();

    printf("Enter Doctor Name (e.g. Dr. Smith): ");
    fgets(newNode->name, sizeof(newNode->name), stdin);
    newNode->name[strcspn(newNode->name, "\n")] = 0;

    printf("Enter Specialization (e.g. Cardiology): ");
    fgets(newNode->specialization, sizeof(newNode->specialization), stdin);
    newNode->specialization[strcspn(newNode->specialization, "\n")] = 0;

    newNode->next = NULL;

    if (docHead == NULL) docHead = newNode;
    else {
        struct Doctor* temp = docHead;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
    
    saveDoctors(); 
    printf("Doctor Registered Successfully!\n");
}

void displayDoctors() {
    if (docHead == NULL) {
        printf("No doctors registered.\n");
        return;
    }
    struct Doctor* temp = docHead;
    printf("\n--- Available Doctors ---\n");
    printf("%-5s %-20s %-20s\n", "ID", "Name", "Specialization");
    printf("--------------------------------------------------\n");
    while (temp != NULL) {
        printf("%-5d %-20s %-20s\n", temp->id, temp->name, temp->specialization);
        temp = temp->next;
    }
}

void deleteDoctor() {
    if (docHead == NULL) {
        printf("No doctors to delete.\n");
        return;
    }
    int id;
    printf("Enter Doctor ID to delete: ");
    scanf("%d", &id);

    struct Doctor *temp = docHead, *prev = NULL;

    if (temp != NULL && temp->id == id) {
        docHead = temp->next;
        free(temp);
        saveDoctors(); 
        printf("Doctor deleted successfully.\n");
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Doctor ID not found.\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    saveDoctors(); 
    printf("Doctor deleted successfully.\n");
}

void admitPatient() {
    struct Patient* newNode = (struct Patient*) malloc(sizeof(struct Patient));
    printf("Enter Patient ID: ");
    scanf("%d", &newNode->id);
    getchar();

    printf("Enter Patient Name: ");
    fgets(newNode->name, sizeof(newNode->name), stdin);
    newNode->name[strcspn(newNode->name, "\n")] = 0;

    printf("Enter Age: ");
    scanf("%d", &newNode->age);
    getchar();

    printf("Enter Disease/Department (e.g. Cardiology): ");
    fgets(newNode->disease, sizeof(newNode->disease), stdin);
    newNode->disease[strcspn(newNode->disease, "\n")] = 0;

    newNode->next = NULL;

    if (patHead == NULL) patHead = newNode;
    else {
        struct Patient* temp = patHead;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
    }
    
    savePatients();
    printf("Patient Admitted Successfully!\n");
}

void getDoctorForDisease(char* disease, char* buffer) {
    struct Doctor* temp = docHead;
    while (temp != NULL) {
       
        if (strcmp(temp->specialization, disease) == 0) {
            strcpy(buffer, temp->name);
            return;
        }
        temp = temp->next;
    }
    strcpy(buffer, "General Physician (Pending)");
}

void displayPatients() {
    if (patHead == NULL) {
        printf("No patients currently admitted.\n");
        return;
    }
    struct Patient* temp = patHead;
    char assignedDoc[50];

    printf("\n--- Patient Records & Assigned Doctors ---\n");
    while (temp != NULL) {
        getDoctorForDisease(temp->disease, assignedDoc);
        printf("ID: %d | Name: %s | Age: %d\n", temp->id, temp->name, temp->age);
        printf("   Diagnosis: %s\n", temp->disease);
        printf("   >> Assigned Doctor: %s\n", assignedDoc);
        printf("------------------------------------------\n");
        temp = temp->next;
    }
}

void dischargePatient() {
    if (patHead == NULL) {
        printf("No patients to discharge.\n");
        return;
    }
    int id;
    printf("Enter Patient ID to discharge: ");
    scanf("%d", &id);

    struct Patient *temp = patHead, *prev = NULL;

    if (temp != NULL && temp->id == id) {
        patHead = temp->next;
        free(temp);
        savePatients(); 
        printf("Patient discharged successfully.\n");
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Patient not found.\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    savePatients(); 
    printf("Patient discharged successfully.\n");
}

void clearMemory() {
    struct Doctor* dTemp;
    while (docHead != NULL) {
        dTemp = docHead;
        docHead = docHead->next;
        free(dTemp);
    }
    struct Patient* pTemp;
    while (patHead != NULL) {
        pTemp = patHead;
        patHead = patHead->next;
        free(pTemp);
    }
}
