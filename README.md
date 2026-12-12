# Student Management System

A menu-driven console application in C for managing student records. Data is stored in a file, so records are still there the next time you run the program.

## Features

- Add a student (roll number, name, branch, marks)
- View all students in a formatted table
- Search by roll number
- Update or delete a record
- Show the top 3 students by marks
- Show class statistics: count, average, highest and lowest marks
- Input validation: duplicate roll numbers, empty fields, marks outside 0-100 and non-numeric input are all rejected

## Concepts used

Structures, arrays, functions, binary file handling (`fopen`, `fread`, `fwrite`), sorting with `qsort`, and input validation.

## Build and run

```
gcc -Wall -Wextra -std=c99 -o sms main.c
./sms
```

On Windows, run `sms.exe`. Records are saved in `students.dat` in the folder you run it from.

## Example

```
===== Student Management System =====
1. Add student
2. View all students
...
Enter your choice: 2

Roll     Name                      Branch       Marks
------------------------------------------------------
101      Asha Rao                  CSE          88.50
102      Rahul Kumar               ECE          80.00
```

## Possible improvements

- Use dynamic memory instead of a fixed array of 200 students
- Search by name
- Export records to a CSV file
