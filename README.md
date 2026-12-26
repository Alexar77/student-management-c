# Student Management in C

A console program that keeps a list of students in a file. You can add, find, rename, delete and print students. The list is a doubly linked list. I wrote it for a C programming course at Harokopio University of Athens in 2023.

## Run it

```bash
gcc -Wall -o students.out main.c students.c
./students.out students.txt
```

`students.txt` is where the data is kept. If it does not exist, the program creates it. It has one student per line, the name and then the ID:

```text
Maria Papadopoulou 4821
```

## Menu

```text
********** Student Management System **********
1. Add Student
2. Find Student
3. Delete Student
4. Update Student
5. Print All Students
6. Exit
***********************************************
```

The file is saved after every action.

## Files

| File | What it is |
|---|---|
| `main.c` | The menu and the user input |
| `students.c`, `students.h` | The linked list, and reading and writing the file |

## Changes since the coursework version

- Two students could get the same random ID. Every new ID is now checked against the list, which can hold up to 10,000 students.
- Greek names longer than 9 letters were refused as "too long". There is now space for 99 bytes, which is about 49 Greek letters.
- A long name in "Update Student" was cut, and the rest was read as a menu choice. It now gives an error.
- Empty names are not accepted.
- The program no longer runs forever if the input ends early.
- Lines in the file that are too long are skipped as a whole.

Tested with GCC and AddressSanitizer on Linux, including 2,000 students added in a row with no duplicate IDs.

## Author

Alex Aratos
