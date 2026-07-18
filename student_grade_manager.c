/*
 * Student Grade Manager
 * -----------------------
 * Demonstrates: structs, arrays of structs, functions, basic statistics
 * (average, highest, lowest) and letter-grade assignment.
 */

#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 50
#define NAME_LEN 50

typedef struct {
    char name[NAME_LEN];
    float scores[5];   // up to 5 subject scores per student
    int num_scores;
    float average;
    char letter_grade;
} Student;

Student students[MAX_STUDENTS];
int student_count = 0;

// Calculate average score for a single student
float calculate_average(Student* s) {
    float sum = 0;
    for (int i = 0; i < s->num_scores; i++) {
        sum += s->scores[i];
    }
    return s->num_scores > 0 ? sum / s->num_scores : 0;
}

// Assign a letter grade based on average score
char assign_letter_grade(float average) {
    if (average >= 90) return 'A';
    if (average >= 80) return 'B';
    if (average >= 70) return 'C';
    if (average >= 60) return 'D';
    return 'F';
}

// Add a new student with their scores
void add_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("Cannot add more students. Limit reached.\n");
        return;
    }

    Student* s = &students[student_count];

    printf("Enter student name: ");
    scanf(" %[^\n]", s->name);  // reads full line including spaces

    printf("How many subject scores (1-5)? ");
    scanf("%d", &s->num_scores);
    if (s->num_scores < 1 || s->num_scores > 5) {
        printf("Invalid number of scores. Defaulting to 1.\n");
        s->num_scores = 1;
    }

    for (int i = 0; i < s->num_scores; i++) {
        printf("Enter score %d (0-100): ", i + 1);
        scanf("%f", &s->scores[i]);
    }

    s->average = calculate_average(s);
    s->letter_grade = assign_letter_grade(s->average);

    student_count++;
    printf("Added %s with average %.2f (%c)\n", s->name, s->average, s->letter_grade);
}

// Display all students in a table
void display_all() {
    if (student_count == 0) {
        printf("No students recorded yet.\n");
        return;
    }

    printf("\n%-20s%-10s%-10s\n", "Name", "Average", "Grade");
    printf("--------------------------------------\n");
    for (int i = 0; i < student_count; i++) {
        printf("%-20s%-10.2f%-10c\n",
               students[i].name, students[i].average, students[i].letter_grade);
    }
}

// Find and display class statistics
void class_statistics() {
    if (student_count == 0) {
        printf("No students recorded yet.\n");
        return;
    }

    float total = 0;
    float highest = students[0].average;
    float lowest = students[0].average;
    int highest_idx = 0, lowest_idx = 0;

    for (int i = 0; i < student_count; i++) {
        total += students[i].average;
        if (students[i].average > highest) {
            highest = students[i].average;
            highest_idx = i;
        }
        if (students[i].average < lowest) {
            lowest = students[i].average;
            lowest_idx = i;
        }
    }

    float class_average = total / student_count;

    printf("\n=== Class Statistics ===\n");
    printf("Class average: %.2f\n", class_average);
    printf("Highest average: %.2f (%s)\n", highest, students[highest_idx].name);
    printf("Lowest average: %.2f (%s)\n", lowest, students[lowest_idx].name);
}

// Search for a student by name
void search_student() {
    char query[NAME_LEN];
    printf("Enter name to search: ");
    scanf(" %[^\n]", query);

    for (int i = 0; i < student_count; i++) {
        if (strcmp(students[i].name, query) == 0) {
            printf("\nFound: %s\n", students[i].name);
            printf("Scores: ");
            for (int j = 0; j < students[i].num_scores; j++) {
                printf("%.1f ", students[i].scores[j]);
            }
            printf("\nAverage: %.2f (%c)\n", students[i].average, students[i].letter_grade);
            return;
        }
    }
    printf("Student '%s' not found.\n", query);
}

int main() {
    int choice;

    printf("=== Student Grade Manager ===\n");

    while (1) {
        printf("\n1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Class statistics\n");
        printf("4. Search student by name\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                display_all();
                break;
            case 3:
                class_statistics();
                break;
            case 4:
                search_student();
                break;
            case 5:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}
