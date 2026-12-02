#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS 200
#define NAME_LEN 60

typedef struct {
    int roll;
    char name[NAME_LEN];
    int total_classes;
    int present;
    float marks;
} Student;

void loadStudents(Student students[], int *count);
void saveStudents(const Student students[], int count);
void addStudent(Student students[], int *count);
void displayStudents(const Student students[], int count);
void searchByName(const Student students[], int count);
void searchByRoll(Student students[], int count);
void sortByRoll(Student students[], int count);
void sortByName(Student students[], int count);
void markAttendance(Student students[], int count);
void enterMarks(Student students[], int count);
void showReports(const Student students[], int count);
void showDSADemonstration(void);
void printStudent(const Student *s);

#endif
