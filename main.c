#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "students.h"

// Function to get the error message corresponding to a result
const char* getErrorMessage(Result result) {
    switch (result) {
        case NO_ERR:
            return "No error";
        case MALLOC_ERR:
            return "Memory allocation error";
        case F_READ_ERR:
            return "Error reading from file";
        case F_WRITE_ERR:
            return "Error writing to file";
        case NON_INIT_LIST:
            return "List is not initialized";
        case SYNTAX_ERR:
            return "Syntax error";
        case UNKNOWN_ERR:
        default:
            return "Unknown error";
    }
}

void freeList(list l) {
    node current = l->head;
    while (current != NULL) {
        node nextNode = current->next;
        free(current);
        current = nextNode;
    }
    free(l);
}

int main(int argc, char* argv[]) {

    list students;

    // Check if the user has provided a filename
    if(argc < 2) {
        printf("Please provide the filename as an argument in the command line.\n");
        return 1;  // Exit with an error code
    }

    char *filename = argv[1];

    Result result = load(filename, &students);
    if (isError(result)) {
        printf("Error loading student data: %s\n", getErrorMessage(result));
        return 1;
    }

    int choice;
    student s;
    unsigned long id;

    do {
        result = save(filename, students);
        if (isError(result)) {
            return result;
        }
        printMenu();
        do {
            if (scanf("%d", &choice) != 1 || choice < 1 || choice > 6) {
                printf("Error reading a number between 1 and 6, try again: ");
                while (getchar() != '\n')
                    ;
            } else {
                break;
            }
        } while (1);
        while (getchar() != '\n');

        switch (choice) {
            /*
                printf("Enter student name: ");
                fgets(s.name, sizeof(s.name), stdin);
                s.name[strcspn(s.name, "\n")] = '\0';  // Remove newline
                */
            case 1:
                
                printf("Enter student name: ");
                if (fgets(s.name, sizeof(s.name), stdin)) {
                    // If the string is too long, discard the rest and print an error message
                    if (strchr(s.name, '\n') == NULL) {
                        int c;
                        // discard the rest of characters in the input buffer
                        while ((c = getchar()) != '\n' && c != EOF);
                        printf("Error: Input is too long.\n");
                    } else {
                        // Remove newline character
                        s.name[strcspn(s.name, "\n")] = '\0';
                        s.id = generateId();
                        result = addStudent(s, students);
                        if (isError(result)) {
                            printf("Error adding student: %s\n", getErrorMessage(result));
                        } else {
                            printf("Student added successfully. ID: %lu\n", s.id);
                        }
                    }
                } else {
                    // fgets failed
                    printf("Error: Failed to read input.\n");
                }
                break;
            case 2:
                printf("Enter student ID: ");
                if (scanf("%lu", &id) != 1) {
                    printf("Error reading student ID\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');
                result = findStudent(id, students, &s);
                if (isError(result)) {
                    printf("Error finding student: %s\n", getErrorMessage(result));
                } else {
                    printf("Student found:\n");
                    printStudent(s);
                }
                break;
            case 3:
                printf("Enter student ID: ");
                if (scanf("%lu", &id) != 1) {
                    printf("Error reading student ID\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');
                result = deleteStudentById(id, students);
                if (isError(result)) {
                    printf("Error deleting student: %s\n", getErrorMessage(result));
                } else {
                    printf("Student deleted successfully\n");
                }
                break;
            case 4:
                printf("Enter student ID: ");
                if (scanf("%lu", &id) != 1) {
                    printf("Error reading student ID\n");
                    while (getchar() != '\n');
                    break;
                }
                while (getchar() != '\n');
                result = findStudent(id, students, &s);
                if (isError(result)) {
                    printf("Error finding student: %s\n", getErrorMessage(result));
                } else {
                    printf("Enter new student name: ");
                    fgets(s.name, sizeof(s.name), stdin);
                    s.name[strcspn(s.name, "\n")] = '\0';  // Remove newline
                    result = updateStudent(s, students);
                    if (isError(result)) {
                        printf("Error updating student: %s\n", getErrorMessage(result));
                    } else {
                        printf("Student updated successfully\n");
                    }
                }
                break;
            case 5:
                printStudents(students);
                break;
            case 6:
                printf("Exiting...\n");
                break;
        }
        printf("\n");
    } while (choice != 6);

    freeList(students);

    return 0;
}