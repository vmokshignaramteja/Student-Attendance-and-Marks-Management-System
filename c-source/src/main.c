#include <stdio.h>
#include "student.h"

static void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static int readChoice(void) {
    int choice;
    if (scanf("%d", &choice) != 1) {
        clearInput();
        return -1;
    }
    clearInput();
    return choice;
}

int main(void) {
    Student students[MAX_STUDENTS];
    int count = 0, choice;

    loadStudents(students, &count);

    do {
        printf("\n====================================================\n");
        printf(" STUDENT ATTENDANCE & MARKS MANAGEMENT SYSTEM\n");
        printf("               DSA USING C\n");
        printf("====================================================\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search student by name (Linear Search)\n");
        printf("4. Search student by roll number (Binary Search)\n");
        printf("5. Sort students by roll number (Merge Sort)\n");
        printf("6. Sort students by name (Merge Sort)\n");
        printf("7. Mark attendance\n");
        printf("8. Enter / update marks\n");
        printf("9. View attendance and marks report\n");
        printf("10. DSA algorithm explanation\n");
        printf("0. Save and exit\n");
        printf("----------------------------------------------------\n");
        printf("Enter your choice: ");

        choice = readChoice();

        switch (choice) {
            case 1: addStudent(students, &count); break;
            case 2: displayStudents(students, count); break;
            case 3: searchByName(students, count); break;
            case 4: searchByRoll(students, count); break;
            case 5: sortByRoll(students, count); break;
            case 6: sortByName(students, count); break;
            case 7: markAttendance(students, count); break;
            case 8: enterMarks(students, count); break;
            case 9: showReports(students, count); break;
            case 10: showDSADemonstration(); break;
            case 0:
                saveStudents(students, count);
                printf("\nData saved successfully. Thank you!\n");
                break;
            default:
                printf("\nInvalid choice. Please enter a number from the menu.\n");
        }
    } while (choice != 0);

    return 0;
}
