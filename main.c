
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Date structure
struct date {
    int year;
    int month;
    int day;
};

// Student structure
struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

// Function to create a student
struct student *create_student(int number, char name[],
                               double grade,
                               int year, int month, int day) {

    struct student *s = malloc(sizeof(struct student));

    if (s == NULL) {
        exit(1);
    }

    s->birthday = malloc(sizeof(struct date));

    if (s->birthday == NULL) {
        free(s);
        exit(1);
    }

    s->number = number;
    strcpy(s->name, name);
    s->grade = grade;

    s->birthday->year = year;
    s->birthday->month = month;
    s->birthday->day = day;

    s->next = NULL;

    return s;
}

int main() {

    struct student *head;
    struct student *second;
    struct student *third;
    struct student *fourth;

    struct student *p;
    struct student *best;
    struct student *next;

    int number;
    int year, month, day;
    int i = 1;

    double grade;
    double total = 0.0;
    double average;

    char name[10];

    // Create first student
    head = create_student(202611111, "Park", 3.42,
                          2005, 3, 15);

    // Create second student
    second = create_student(202622222, "Kim", 4.31,
                            2004, 11, 2);

    // Create third student
    third = create_student(202633333, "Lee", 2.98,
                           2006, 7, 21);

    // Create fourth student
    fourth = create_student(0, "", 0.0, 0, 0, 0);

    // Read fourth student's information
    scanf("%d %9s %lf", &number, name, &grade);

    fourth->number = number;
    strcpy(fourth->name, name);
    fourth->grade = grade;

    scanf("%d %d %d",
          &fourth->birthday->year,
          &fourth->birthday->month,
          &fourth->birthday->day);

    // Link all students
    head->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = NULL;

    // Traverse the linked list
    best = head;

    for (p = head; p != NULL; p = p->next) {

        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               i,
               p->number,
               p->name,
               p->grade,
               p->birthday->year,
               p->birthday->month,
               p->birthday->day);

        total = total + p->grade;

        if (p->grade > best->grade) {
            best = p;
        }

        i++;
    }

    // Calculate average
    average = total / 4.0;

    // Print total, average and best student
    printf("Total: %.2f\n", total);
    printf("Average: %.2f\n", average);
    printf("Best: %s\n", best->name);

    // Free allocated memory
    p = head;

    while (p != NULL) {

        next = p->next;

        free(p->birthday);
        free(p);

        p = next;
    }

    return 0;
}
