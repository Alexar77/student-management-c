#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "students.h"



// Function to print the menu options
void printMenu() {
    printf("********** Student Management System **********\n"
           "1. Add Student\n"
           "2. Find Student\n"
           "3. Delete Student\n"
           "4. Update Student\n"
           "5. Print All Students\n"
           "6. Exit\n"
           "***********************************************\n"
           "Enter your choice: ");
}

// Function to print a single student's information
void printStudent(student s) {
    printf("Name: %s\nID: %lu\n-----------------------------------------------\n", s.name, s.id);
}

// Function to print all students' information in a list
void printStudents(list l) {
    if (l->head == NULL) {
        printf("No students found\n");
        return;
    }

    node current = l->head;
    while (current != NULL) {
        printStudent(current->data);
        current = current->next;
    }
}

// The function retrieves student data from a file and stores it in a list, while also correcting or skipping any data that does not match the expected format.
Result load(char* filename, list* l) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        // If the file doesn't exist, initialize an empty list
        *l = (list)malloc(sizeof(struct listR));
        if (*l == NULL) {
            return MALLOC_ERR;
        }
        (*l)->head = NULL;
        (*l)->tail = NULL;
        return NO_ERR;
    }

    // File exists, so create an empty list
    *l = (list)malloc(sizeof(struct listR));
    if (*l == NULL) {
        fclose(file);
        return MALLOC_ERR;
    }
    (*l)->head = NULL;
    (*l)->tail = NULL;

    char line[MAXSTRING + 30]; // Assuming the line format: <name> <id>
    while (fgets(line, sizeof(line), file) != NULL) {
        if (strchr(line, '\n') == NULL && !feof(file)) {
            // The line does not fit, so discard the rest of it as well
            int c;
            while ((c = fgetc(file)) != '\n' && c != EOF);
            printf("Invalid line format (too long): %s\n", line);
            continue;
        }
        student s;
        char* last_space = strrchr(line, ' ');  // Find the last space
        if (last_space == NULL) {
            printf("Invalid line format: %s\n", line);
            continue;  // Skip the current line and proceed with the next
        }

        // Everything before the last space is treated as the name
        size_t name_length = last_space - line;
        if (name_length >= sizeof(s.name)) {
            // Make sure that the name is within limits
            printf("Invalid line format (Name length exceeds limit): %s\n", line);
            continue;  // Skip the current line and proceed with the next
        }
        strncpy(s.name, line, name_length);  // Copy the name
        s.name[name_length] = '\0';  // Null-terminate the name

        // Everything after the last space is treated as the ID
        int id_read = sscanf(last_space, "%lu", &(s.id));
        if (id_read != 1) {
            printf("Invalid line format: %s\n", line);
            continue;  // Skip the current line and proceed with the next
        }

        Result result = addStudent(s, *l);
        if (isError(result)) {
            fclose(file);
            return result;
        }
    }

    fclose(file);
    return NO_ERR;
}

// Function to save the student data from a list into a file
Result save(char* filename, list l) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL){
        return F_WRITE_ERR;
    }
    node current = l->head;
    while (current != NULL) {
        fprintf(file, "%s %lu\n", current->data.name, current->data.id);
        current = current->next;
    }

    fclose(file);
    return NO_ERR;
}

// Function to add a student to the list
Result addStudent(student s, list l) {
    if (l == NULL){
        return NON_INIT_LIST;
    }
    node newNode = (node)malloc(sizeof(struct nodeR));
    if (newNode == NULL){
        return MALLOC_ERR;
    }
    newNode->data = s;
    newNode->next = NULL;
    newNode->previous = NULL;

    if (l->head == NULL) {
        // The list is empty, so set the new node as both the head and tail
        l->head = newNode;
        l->tail = newNode;
    } else {
        // Add the new node at the tail of the list
        l->tail->next = newNode;
        newNode->previous = l->tail;
        l->tail = newNode;
    }


    return NO_ERR;
}

// Function to find a student's node by ID
Result findStudentNode(unsigned long id, list l, node* resultNode) {
    if (l == NULL){
        return NON_INIT_LIST;
    }
    *resultNode = NULL;
    node current = l->head;
    while (current != NULL) {
        if (current->data.id == id) {
            *resultNode = current;
            return NO_ERR;
        }
        current = current->next;
    }

    return SYNTAX_ERR;
}

Result findStudent(unsigned long id, list l, student* resultStudent) {
    if (l == NULL) {
        return NON_INIT_LIST;
    }

    node resultNode;
    Result result = findStudentNode(id, l, &resultNode);
    if (result == SYNTAX_ERR) {
        return SYNTAX_ERR;  // ID not found
    } else if (result != NO_ERR) {
        return result;
    }

    *resultStudent = resultNode->data;
    return NO_ERR;
}

Result deleteStudentById(unsigned long id, list l) {
    if (l == NULL) {
        return NON_INIT_LIST;
    }
    node resultNode;
    Result result = findStudentNode(id, l, &resultNode);
    if (result != NO_ERR) {
        return result;
    }
    if (resultNode == l->head && resultNode == l->tail) {
        // Only one node in the list, so set head and tail to NULL
        l->head = NULL;
        l->tail = NULL;
    } else if (resultNode == l->head) {
        // The node to delete is the head, so update the head to the next node
        l->head = resultNode->next;
        l->head->previous = NULL;
    } else if (resultNode == l->tail) {
        // The node to delete is the tail, so update the tail to the previous node
        l->tail = resultNode->previous;
        l->tail->next = NULL;
    } else {
        // The node to delete is in the middle of the list, so update the previous and next nodes
        resultNode->previous->next = resultNode->next;
        resultNode->next->previous = resultNode->previous;
    }

    free(resultNode);


    return NO_ERR;
}

// Function to update a student's information in the list
Result updateStudent(student s, list l) {
    if (l == NULL){
        return NON_INIT_LIST;
    }
    node resultNode;
    Result result = findStudentNode(s.id, l, &resultNode);
    if (result != NO_ERR){
        return result;
    }
    resultNode->data = s;

    return NO_ERR;
}

// Function to check if a result indicates an error
int isError(Result result) {
    return result != NO_ERR;
}

// Function to generate a random ID for a student
unsigned long generateId() {
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        initialized = 1;
    }
    
    unsigned long id = rand() % 10000;
    return id;
}

// Function to generate an ID that no other student in the list has
Result generateUniqueId(list l, unsigned long* id) {
    if (l == NULL) {
        return NON_INIT_LIST;
    }
    node existing;
    *id = generateId();
    for (int tries = 0; tries < 10000; tries++) {
        if (findStudentNode(*id, l, &existing) == SYNTAX_ERR) {
            return NO_ERR;
        }
        *id = (*id + 1) % 10000;  // Taken, so try the next one
    }
    return UNKNOWN_ERR;  // All 10000 IDs are in use
}
