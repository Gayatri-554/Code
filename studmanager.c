#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define FILE_NAME "students_data.dat"

// Structure to hold student details
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Function prototypes
void addStudent(Student students[], int *count);
void displayStudents(const Student students[], int count);
void searchStudent(const Student students[], int count);
void updateStudent(Student students[], int count);
void deleteStudent(Student students[], int *count);
void saveToFile(const Student students[], int count);
void loadFromFile(Student students[], int *count);

int main() {
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    // Load existing records at startup
    loadFromFile(students, &count);

    while (1) {
        printf("\n=== Student Management System ===\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Save & Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                addStudent(students, &count);
                break;
            case 2:
                displayStudents(students, count);
                break;
            case 3:
                searchStudent(students, count);
                break;
            case 4:
                updateStudent(students, count);
                break;
            case 5:
                deleteStudent(students, &count);
                break;
            case 6:
                saveToFile(students, count);
                printf("Records saved. Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void addStudent(Student students[], int *count) {
    if (*count >= MAX_STUDENTS) {
        printf("Database is full!\n");
        return;
    }

    Student newStudent;
    printf("Enter Student ID: ");
    scanf("%d", &newStudent.id);

    // Check for duplicate ID
    for (int i = 0; i < *count; i++) {
        if (students[i].id == newStudent.id) {
            printf("Error: Student with ID %d already exists.\n", newStudent.id);
            return;
        }
    }

    printf("Enter Name: ");
    getchar(); // Consume newline left by scanf
    fgets(newStudent.name, sizeof(newStudent.name), stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = '\0'; // Remove trailing newline

    printf("Enter Age: ");
    scanf("%d", &newStudent.age);

    printf("Enter GPA: ");
    scanf("%f", &newStudent.gpa);

    students[*count] = newStudent;
    (*count)++;
    printf("Student added successfully!\n");
}

void displayStudents(const Student students[], int count) {
    if (count == 0) {
        printf("No records found.\n");
        return;
    }

    printf("\n%-10s %-25s %-8s %-8s\n", "ID", "Name", "Age", "GPA");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10d %-25s %-8d %-8.2f\n", 
               students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
}

void searchStudent(const Student students[], int count) {
    int id;
    printf("Enter Student ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("\nRecord Found:\n");
            printf("ID: %d | Name: %s | Age: %d | GPA: %.2f\n", 
                   students[i].id, students[i].name, students[i].age, students[i].gpa);
            return;
        }
    }
    printf("Student with ID %d not found.\n", id);
}

void updateStudent(Student students[], int count) {
    int id;
    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("Enter New Name: ");
            getchar();
            fgets(students[i].name, sizeof(students[i].name), stdin);
            students[i].name[strcspn(students[i].name, "\n")] = '\0';

            printf("Enter New Age: ");
            scanf("%d", &students[i].age);

            printf("Enter New GPA: ");
            scanf("%f", &students[i].gpa);

            printf("Record updated successfully!\n");
            return;
        }
    }
    printf("Student with ID %d not found.\n", id);
}

void deleteStudent(Student students[], int *count) {
    int id;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < *count; i++) {
        if (students[i].id == id) {
            // Shift remaining elements left
            for (int j = i; j < *count - 1; j++) {
                students[j] = students[j + 1];
            }
            (*count)--;
            printf("Record deleted successfully!\n");
            return;
        }
    }
    printf("Student with ID %d not found.\n", id);
}

void saveToFile(const Student students[], int count) {
    FILE *file = fopen(FILE_NAME, "wb");
    if (file == NULL) {
        printf("Error opening file for saving!\n");
        return;
    }
    fwrite(&count, sizeof(int), 1, file);
    fwrite(students, sizeof(Student), count, file);
    fclose(file);
}

void loadFromFile(Student students[], int *count) {
    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) {
        return; // No existing file yet
    }
    fread(count, sizeof(int), 1, file);
    fread(students, sizeof(Student), *count, file);
    fclose(file);
}
