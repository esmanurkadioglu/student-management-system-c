#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

/* STUDENT */
struct student {
    int stdId;
    char name[30];
};
typedef struct student Student;

/* ID INDEX */
struct stdIDLL {
    int stdID;
    Student *addr;
    struct stdIDLL *next;
};
typedef struct stdIDLL stdIDLL;

/* NAME INDEX */
struct stdNameLL {
    char name[30];
    Student *addr;
    struct stdNameLL * next;
};
typedef struct stdNameLL stdNameLL;

/* HEAD */
stdIDLL *IDListHEAD = NULL;
stdNameLL *NameListHEAD = NULL;

void insertID(Student *student);
void insertName(Student *student);

/* ADD STUDENT */
void addStudent(int id, char name[]) {
    Student *s = (Student*)malloc(sizeof(Student));
    s->stdId = id;
    strcpy(s->name, name);

    insertID(s);
    insertName(s);
}

/* INSERT ID */
void insertID(Student *student) {
    stdIDLL *newNode = (stdIDLL*)malloc(sizeof(stdIDLL));
    newNode->stdID = student->stdId;
    newNode->addr = student;
    newNode->next = NULL;

    if (IDListHEAD == NULL) {
        IDListHEAD = newNode;
        return;
    }

    if (student->stdId < IDListHEAD->stdID) {
        newNode->next = IDListHEAD;
        IDListHEAD = newNode;
        return;
    }

    stdIDLL *temp = IDListHEAD;
    while (temp->next != NULL) {
        if (temp->next->stdID > student->stdId)
            break;
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

/* INSERT NAME */
void insertName(Student *student) {
    stdNameLL *newNode = (stdNameLL*)malloc(sizeof(stdNameLL));
    strcpy(newNode->name, student->name);
    newNode->addr = student;
    newNode->next = NULL;

    if (NameListHEAD == NULL) {
        NameListHEAD = newNode;
        return;
    }

    if (strcmp(student->name, NameListHEAD->name) < 0) {
        newNode->next = NameListHEAD;
        NameListHEAD = newNode;
        return;
    }

    stdNameLL *temp = NameListHEAD;
    while (temp->next != NULL) {
        if (strcmp(temp->next->name, student->name) > 0)
            break;
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

/* SEARCH BY ID */
Student *schViaStdID(int id) {
    stdIDLL *temp = IDListHEAD;

    while (temp != NULL) {
        if (temp->stdID == id) {
            return temp->addr;
        }
        temp = temp->next;
    }

    return NULL;
}

/* SEARCH BY NAME */
Student *schViaStdName(char name[]) {
    stdNameLL *temp = NameListHEAD;

    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            return temp->addr;
        }
        temp = temp->next;
    }

    return NULL;
}

/* DISPLAY BY ID */
void dispAllViaStdId() {
    stdIDLL *temp = IDListHEAD;

    while (temp != NULL) {
        printf("ID: %d Name: %s\n", temp->addr->stdId, temp->addr->name);
        temp = temp->next;
    }
}

/* DISPLAY BY NAME */
void dispAllViaStdName() {
    stdNameLL *temp = NameListHEAD;

    while (temp != NULL) {
        printf("ID: %d Name: %s\n", temp->addr->stdId, temp->addr->name);
        temp = temp->next;
    }
}


/* DELETE */
void delStudent(int id){
    struct stdIDLL *currID = IDListHEAD, *prevID = NULL;

    
    while(currID != NULL && currID->stdID != id){
        prevID = currID;
        currID = currID->next;
    }

    if(currID == NULL){
        printf("Student not found.\n");
        return;
    }

    Student *tempStudent = currID->addr;


    if(prevID == NULL)
        IDListHEAD = currID->next;
    else
        prevID->next = currID->next;

    free(currID);

    
    struct stdNameLL *currName = NameListHEAD, *prevName = NULL;

    while(currName != NULL && currName->addr != tempStudent){
        prevName = currName;
        currName = currName->next;
    }

    if(currName != NULL){
        if(prevName == NULL)
            NameListHEAD = currName->next;
        else
            prevName->next = currName->next;

        free(currName);
    }

    
    free(tempStudent);

    printf("The student is deleted.\n");
}


/*UPDATE */
void updStudent(int id){
    struct stdIDLL *curr = IDListHEAD;

    
    while(curr != NULL && curr->stdID != id){
        curr = curr->next;
    }

    if(curr == NULL){
        printf("Student is not found.\n");
        return;
    }

    Student *std = curr->addr;

    int newID;
    char newName[30];

    printf("Enter new ID:");
    scanf("%d", &newID);

    printf("Enter new name:");
    scanf("%s", newName);

  
    if(newID != std->stdId){
        delStudent(std->stdId);   
        
        addStudent(newID, newName);
        return;
    }

    
    if(strcmp(std->name, newName) != 0){

        
        struct stdNameLL *currName = NameListHEAD, *prevName = NULL;

        while(currName != NULL && currName->addr != std){
            prevName = currName;
            currName = currName->next;
        }

        if(currName != NULL){
            if(prevName == NULL)
                NameListHEAD = currName->next;
            else
                prevName->next = currName->next;

            free(currName);
        }

    
        strcpy(std->name, newName);

         insertName(std);
    }

    printf("Updated.\n");
}


/* MAIN */
int main() {
    int choice;
    int id;
    char name[30];
    Student *found = NULL;

    // Sample initial data
    addStudent(333, "Ahmet");
    addStudent(123, "Ali");
    addStudent(111, "Veli");

    do {
        printf("\n=== STUDENT MANAGEMENT SYSTEM ===\n");
        printf("1. Add Student\n");
        printf("2. Display All (Sorted by ID)\n");
        printf("3. Display All (Sorted by Name)\n");
        printf("4. Search Student by ID\n");
        printf("5. Search Student by Name\n");
        printf("6. Delete Student\n");
        printf("7. Update Student\n");
        printf("0. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Student ID: ");
                scanf("%d", &id);
                printf("Enter Student Name: ");
                scanf("%s", name);
                addStudent(id, name);
                printf("Student added successfully.\n");
                break;

            case 2:
                printf("\n--- Students Sorted by ID ---\n");
                dispAllViaStdId();
                break;

            case 3:
                printf("\n--- Students Sorted by Name ---\n");
                dispAllViaStdName();
                break;

            case 4:
                printf("Enter Student ID to search: ");
                scanf("%d", &id);
                found = schViaStdID(id);
                if (found != NULL)
                    printf("Found -> ID: %d, Name: %s\n", found->stdId, found->name);
                else
                    printf("Student not found.\n");
                break;

            case 5:
                printf("Enter Student Name to search: ");
                scanf("%s", name);
                found = schViaStdName(name);
                if (found != NULL)
                    printf("Found -> ID: %d, Name: %s\n", found->stdId, found->name);
                else
                    printf("Student not found.\n");
                break;

            case 6:
                printf("Enter Student ID to delete: ");
                scanf("%d", &id);
                delStudent(id);
                break;

            case 7:
                printf("Enter Student ID to update: ");
                scanf("%d", &id);
                updStudent(id);
                break;

            case 0:
                printf("Exiting program. Goodbye!\n");
                break;

            default:
                printf("Invalid option! Please enter a number between 0 and 7.\n");
        }
    } while (choice != 0);

    return 0;
}


