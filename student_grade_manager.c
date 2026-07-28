#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_LEN 50

typedef struct {
    int roll_no;
    char name[NAME_LEN];
    float scores[10];
    int num_scores;
    float average;
    char letter_grade;
} Student;

Student students[MAX_STUDENTS];
int student_count = 0;

float calculate_average(Student* s) {
    float sum = 0;
    for (int i = 0; i < s->num_scores; i++) {
        sum += s->scores[i];
    }
    return s->num_scores > 0 ? sum / s->num_scores : 0;
}

char assign_letter_grade(float average) {
    if (average >= 90) return 'A';
    if (average >= 80) return 'B';
    if (average >= 70) return 'C';
    if (average >= 60) return 'D';
    return 'F';
}

int roll_no_exists(int roll_no) {
    for (int i = 0; i < student_count; i++) {
        if (students[i].roll_no == roll_no) return 1;
    }
    return 0;
}

void add_student() {
    if (student_count >= MAX_STUDENTS) {
        printf("Cannot add more students. Limit reached.\n");
        return;
    }

    Student* s = &students[student_count];

    printf("Enter roll number: ");
    scanf("%d", &s->roll_no);
    if (roll_no_exists(s->roll_no)) {
        printf("A student with roll number %d already exists. Student not added.\n", s->roll_no);
        return;
    }

    printf("Enter student name: ");
    scanf(" %[^\n]", s->name);

    printf("How many subject scores (1-10)? ");
    scanf("%d", &s->num_scores);
    if (s->num_scores < 1 || s->num_scores > 10) {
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
    printf("Added %s (Roll No: %d) with average %.2f (%c)\n", s->name, s->roll_no, s->average, s->letter_grade);
}

void display_all() {
    if (student_count == 0) {
        printf("No students recorded yet.\n");
        return;
    }

    printf("\n%-10s%-20s%-10s%-10s\n", "Roll No", "Name", "Average", "Grade");
    printf("----------------------------------------------\n");
    for (int i = 0; i < student_count; i++) {
        printf("%-10d%-20s%-10.2f%-10c\n",
               students[i].roll_no, students[i].name, students[i].average, students[i].letter_grade);
    }
}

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
    printf("Highest average: %.2f (%s, Roll No: %d)\n", highest, students[highest_idx].name, students[highest_idx].roll_no);
    printf("Lowest average: %.2f (%s, Roll No: %d)\n", lowest, students[lowest_idx].name, students[lowest_idx].roll_no);
}

void search_student() {
    char query[NAME_LEN];
    printf("Enter name to search: ");
    scanf(" %[^\n]", query);

    for (int i = 0; i < student_count; i++) {
        if (strcmp(students[i].name, query) == 0) {
            printf("\nFound: %s (Roll No: %d)\n", students[i].name, students[i].roll_no);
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

// Prints students ranked by average score, highest first.
void print_toppers() {
    if (student_count == 0) {
        printf("No students recorded yet.\n");
        return;
    }

    // Copy so the original students[] order is untouched.
    Student sorted[MAX_STUDENTS];
    for (int i = 0; i < student_count; i++) {
        sorted[i] = students[i];
    }

    // Simple descending bubble sort by average (fine for MAX_STUDENTS = 50).
    for (int i = 0; i < student_count - 1; i++) {
        for (int j = 0; j < student_count - 1 - i; j++) {
            if (sorted[j].average < sorted[j + 1].average) {
                Student temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("\n=== Toppers List ===\n");
    printf("%-6s%-10s%-20s%-10s%-10s\n", "Rank", "Roll No", "Name", "Average", "Grade");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < student_count; i++) {
        printf("%-6d%-10d%-20s%-10.2f%-10c\n",
               i + 1, sorted[i].roll_no, sorted[i].name, sorted[i].average, sorted[i].letter_grade);
    }
}

int main() {
    int choice;

    printf("=== Student Grade Manager ===\n");

    while (1) {
        printf("\n1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Class statistics\n");
        printf("4. Search student by name\n");
        printf("5. Toppers list\n");
        printf("6. Exit\n");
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
                print_toppers();
                break;
            case 6:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}
