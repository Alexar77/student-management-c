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
            return "No student with this ID";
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

// Discards the rest of the current input line
void clearLine(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Reads a student name. Returns FALSE if it is empty, too long or missing
int readName(char* name, size_t size) {
    if (fgets(name, size, stdin) == NULL) {
        printf("Error: Failed to read input.\n");
        return FALSE;
    }
    if (strchr(name, '\n') == NULL && !feof(stdin)) {
        clearLine();
        printf("Error: Input is too long.\n");
        return FALSE;
    }
    name[strcspn(name, "\r\n")] = '\0';  // Remove newline
    if (name[strspn(name, " \t")] == '\0') {
        printf("Error: The name is empty.\n");
        return FALSE;
    }
    return TRUE;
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
            printf("Error saving student data: %s\n", getErrorMessage(result));
            freeList(students);
            return 1;
        }
        printMenu();
        do {
            int read = scanf("%d", &choice);
            if (read == EOF) {
                choice = 6;  // The input ended, so exit
                break;
            }
            if (read != 1 || choice < 1 || choice > 6) {
                printf("Error reading a number between 1 and 6, try again: ");
                clearLine();
            } else {
                break;
            }
        } while (1);
        clearLine();

        switch (choice) {
            case 1:
                printf("Enter student name: ");
                if (!readName(s.name, sizeof(s.name))) {
                    break;
                }
                result = generateUniqueId(students, &s.id);
                if (!isError(result)) {
                    result = addStudent(s, students);
                }
                if (isError(result)) {
                    printf("Error adding student: %s\n", getErrorMessage(result));
                } else {
                    printf("Student added successfully. ID: %lu\n", s.id);
                }
                break;
            case 2:
                printf("Enter student ID: ");
                if (scanf("%lu", &id) != 1) {
                    printf("Error reading student ID\n");
                    clearLine();
                    break;
                }
                clearLine();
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
                    clearLine();
                    break;
                }
                clearLine();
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
                    clearLine();
                    break;
                }
                clearLine();
                result = findStudent(id, students, &s);
                if (isError(result)) {
                    printf("Error finding student: %s\n", getErrorMessage(result));
                } else {
                    printf("Enter new student name: ");
                    if (!readName(s.name, sizeof(s.name))) {
                        break;
                    }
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
