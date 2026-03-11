#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    float grade;
} Student;

void add_students(Student** students, int* count, int* capacity);
void display_students(Student* students, int count);
void sort_students(Student* students, int count);
float calculate_average(Student* students, int count);
void find_top_student(Student* students, int count);
void grade_variance_analysis(Student* students, int count);
void free_memory(Student** students);
void add_students(Student** students, int* count, int* capacity) {
    if (*count >= *capacity) {
        *capacity *= 2;
        Student* temp = (Student*)realloc(*students, (*capacity) * sizeof(Student));
        if (temp == NULL) {
            printf("Memory allocation failed!\n");
            return;
        }
        *students = temp;
    }
    
    Student* current = *students + *count;
    printf("\nEnter Student ID: ");
    scanf("%d", &current->id);
    getchar();
    
    printf("Enter Student Name: ");
    fgets(current->name, 50, stdin);
    current->name[strcspn(current->name, "\n")] = 0;
    
    printf("Enter Grade (0-100): ");
    scanf("%f", &current->grade);
    
    (*count)++;
    printf("\nStudent added successfully!\n");
}

void display_students(Student* students, int count) {
    if (count == 0) {
        printf("\nNo students to display.\n");
        return;
    }
    
    printf("\n%-10s %-30s %-10s\n", "ID", "Name", "Grade");
    printf("----------------------------------------------------\n");
    
    Student* ptr = students;
    for (int i = 0; i < count; i++, ptr++) {
        printf("%-10d %-30s %-10.2f\n", ptr->id, ptr->name, ptr->grade);
    }
}

void sort_students(Student* students, int count) {
    if (count == 0) {
        printf("\nNo students to sort.\n");
        return;
    }
    
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            Student* current = students + j;
            Student* next = students + j + 1;
            
            if (current->grade < next->grade) {
                Student temp = *current;
                *current = *next;
                *next = temp;
            }
        }
    }
    printf("\nStudents sorted by grade (descending)!\n");
}

float calculate_average(Student* students, int count) {
    if (count == 0) {
        printf("\nNo students to calculate average.\n");
        return 0.0;
    }
    
    float sum = 0.0;
    Student* ptr = students;
    
    for (int i = 0; i < count; i++, ptr++) {
        sum += ptr->grade;
    }
    
    float average = sum / count;
    printf("\nAverage Grade: %.2f\n", average);
    return average;
}

void find_top_student(Student* students, int count) {
    if (count == 0) {
        printf("\nNo students to find top student.\n");
        return;
    }
    
    Student* top = students;
    Student* ptr = students + 1;
    
    for (int i = 1; i < count; i++, ptr++) {
        if (ptr->grade > top->grade) {
            top = ptr;
        }
    }
    
    printf("\nTop Student:\n");
    printf("ID: %d | Name: %s | Grade: %.2f\n", top->id, top->name, top->grade);
}

void grade_variance_analysis(Student* students, int count) {
    if (count == 0) {
        printf("\nNo students for variance analysis.\n");
        return;
    }
    
    float sum = 0.0;
    Student* ptr = students;
    for (int i = 0; i < count; i++, ptr++) {
        sum += ptr->grade;
    }
    float mean = sum / count;
    
    float variance_sum = 0.0;
    ptr = students;
    for (int i = 0; i < count; i++, ptr++) {
        float diff = ptr->grade - mean;
        variance_sum += diff * diff;
    }
    float variance = variance_sum / count;
    float std_dev = 0.0;
    
    if (variance > 0) {
        std_dev = variance;
        for (int i = 0; i < 10; i++) {
            std_dev = (std_dev + variance / std_dev) / 2;
        }
    }
    
    printf("\n=== Grade Variance Analysis ===\n");
    printf("Mean Grade: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", std_dev);
    
    if (std_dev < 10) {
        printf("Performance: HIGHLY CONSISTENT\n");
    } else if (std_dev < 20) {
        printf("Performance: MODERATELY CONSISTENT\n");
    } else {
        printf("Performance: HIGHLY VARIED\n");
    }
}

void free_memory(Student** students) {
    if (*students != NULL) {
        free(*students);
        *students = NULL;
    }
}

int main() {
    int capacity = 15;
    int count = 0;
    Student* students = (Student*)malloc(capacity * sizeof(Student));
    
    if (students == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    void (*add_func)(Student**, int*, int*) = add_students;
    void (*display_func)(Student*, int) = display_students;
    void (*sort_func)(Student*, int) = sort_students;
    float (*avg_func)(Student*, int) = calculate_average;
    void (*top_func)(Student*, int) = find_top_student;
    void (*custom_func)(Student*, int) = grade_variance_analysis;
    
    printf("========================================\n");
    printf("  DYNAMIC STUDENT RECORD ENGINE\n");
    printf("========================================\n");
    printf("  Student ID: 0719325524\n");
    printf("  Custom Analysis: Grade Variance\n");
    printf("========================================\n\n");
    
    int choice;
    
    do {
        printf("\n=== Student Record Menu ===\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Sort Students by Grade\n");
        printf("4. Calculate Average Grade\n");
        printf("5. Find Top Student\n");
        printf("6. Grade Variance Analysis\n");
        printf("7. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                add_func(&students, &count, &capacity);
                break;
            case 2:
                display_func(students, count);
                break;
            case 3:
                sort_func(students, count);
                break;
            case 4:
                avg_func(students, count);
                break;
            case 5:
                top_func(students, count);
                break;
            case 6:
                custom_func(students, count);
                break;
            case 7:
                printf("\nExiting program...\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice != 7);
    
    free_memory(&students);
    printf("Memory freed successfully.\n");
    
    return 0;
}
