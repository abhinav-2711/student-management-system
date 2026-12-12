/*
 * Student Management System
 * A menu-driven C program to add, view, search, update and delete
 * student records. Records are saved in a file between runs.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 200
#define NAME_LEN 50
#define DATA_FILE "students.dat"

typedef struct {
    int roll;
    char name[NAME_LEN];
    char branch[20];
    float marks;
} Student;

static Student students[MAX_STUDENTS];
static int count = 0;

/* ---------- input helpers ---------- */

static void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int read_int(const char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clear_line();
            return value;
        }
        if (feof(stdin)) {
            exit(0);
        }
        clear_line();
        printf("Please enter a valid number.\n");
    }
}

static float read_marks(const char *prompt) {
    float value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &value) == 1 && value >= 0 && value <= 100) {
            clear_line();
            return value;
        }
        if (feof(stdin)) {
            exit(0);
        }
        clear_line();
        printf("Marks must be a number between 0 and 100.\n");
    }
}

static void read_text(const char *prompt, char *dest, int size) {
    while (1) {
        printf("%s", prompt);
        if (fgets(dest, size, stdin) == NULL) {
            exit(0);
        }
        dest[strcspn(dest, "\n")] = '\0';
        if (dest[0] != '\0') {
            return;
        }
        printf("This field cannot be empty.\n");
    }
}

/* ---------- file handling ---------- */

static void load_students(void) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        return;
    }
    count = (int)fread(students, sizeof(Student), MAX_STUDENTS, fp);
    fclose(fp);
}

static void save_students(void) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("Error: could not save data to %s\n", DATA_FILE);
        return;
    }
    fwrite(students, sizeof(Student), count, fp);
    fclose(fp);
}

/* ---------- core operations ---------- */

static int find_index(int roll) {
    for (int i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            return i;
        }
    }
    return -1;
}

static void print_header(void) {
    printf("\n%-8s %-25s %-12s %-8s\n", "Roll", "Name", "Branch", "Marks");
    printf("------------------------------------------------------\n");
}

static void print_student(const Student *s) {
    printf("%-8d %-25s %-12s %-8.2f\n", s->roll, s->name, s->branch, s->marks);
}

static void add_student(void) {
    if (count >= MAX_STUDENTS) {
        printf("Database is full.\n");
        return;
    }
    Student s;
    s.roll = read_int("Roll number: ");
    if (s.roll <= 0) {
        printf("Roll number must be positive.\n");
        return;
    }
    if (find_index(s.roll) != -1) {
        printf("A student with roll number %d already exists.\n", s.roll);
        return;
    }
    read_text("Name: ", s.name, NAME_LEN);
    read_text("Branch: ", s.branch, sizeof(s.branch));
    s.marks = read_marks("Marks (0-100): ");

    students[count++] = s;
    save_students();
    printf("Student added successfully.\n");
}

static void view_students(void) {
    if (count == 0) {
        printf("No records found.\n");
        return;
    }
    print_header();
    for (int i = 0; i < count; i++) {
        print_student(&students[i]);
    }
}

static void search_student(void) {
    int roll = read_int("Enter roll number to search: ");
    int idx = find_index(roll);
    if (idx == -1) {
        printf("No student found with roll number %d.\n", roll);
        return;
    }
    print_header();
    print_student(&students[idx]);
}

static void update_student(void) {
    int roll = read_int("Enter roll number to update: ");
    int idx = find_index(roll);
    if (idx == -1) {
        printf("No student found with roll number %d.\n", roll);
        return;
    }
    printf("Updating %s. Enter the new details.\n", students[idx].name);
    read_text("Name: ", students[idx].name, NAME_LEN);
    read_text("Branch: ", students[idx].branch, sizeof(students[idx].branch));
    students[idx].marks = read_marks("Marks (0-100): ");
    save_students();
    printf("Record updated.\n");
}

static void delete_student(void) {
    int roll = read_int("Enter roll number to delete: ");
    int idx = find_index(roll);
    if (idx == -1) {
        printf("No student found with roll number %d.\n", roll);
        return;
    }
    for (int i = idx; i < count - 1; i++) {
        students[i] = students[i + 1];
    }
    count--;
    save_students();
    printf("Record deleted.\n");
}

static int compare_marks_desc(const void *a, const void *b) {
    const Student *x = a;
    const Student *y = b;
    if (x->marks < y->marks) return 1;
    if (x->marks > y->marks) return -1;
    return 0;
}

static void show_toppers(void) {
    if (count == 0) {
        printf("No records found.\n");
        return;
    }
    Student sorted[MAX_STUDENTS];
    memcpy(sorted, students, sizeof(Student) * count);
    qsort(sorted, count, sizeof(Student), compare_marks_desc);

    int top = count < 3 ? count : 3;
    printf("\nTop %d student(s) by marks:", top);
    print_header();
    for (int i = 0; i < top; i++) {
        print_student(&sorted[i]);
    }
}

static void show_statistics(void) {
    if (count == 0) {
        printf("No records found.\n");
        return;
    }
    float total = 0, highest = students[0].marks, lowest = students[0].marks;
    for (int i = 0; i < count; i++) {
        total += students[i].marks;
        if (students[i].marks > highest) highest = students[i].marks;
        if (students[i].marks < lowest) lowest = students[i].marks;
    }
    printf("\nStudents : %d\n", count);
    printf("Average  : %.2f\n", total / count);
    printf("Highest  : %.2f\n", highest);
    printf("Lowest   : %.2f\n", lowest);
}

static void print_menu(void) {
    printf("\n===== Student Management System =====\n");
    printf("1. Add student\n");
    printf("2. View all students\n");
    printf("3. Search by roll number\n");
    printf("4. Update student\n");
    printf("5. Delete student\n");
    printf("6. Show top 3 students\n");
    printf("7. Show class statistics\n");
    printf("0. Exit\n");
}

int main(void) {
    load_students();

    int choice;
    do {
        print_menu();
        choice = read_int("Enter your choice: ");
        switch (choice) {
            case 1: add_student(); break;
            case 2: view_students(); break;
            case 3: search_student(); break;
            case 4: update_student(); break;
            case 5: delete_student(); break;
            case 6: show_toppers(); break;
            case 7: show_statistics(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
