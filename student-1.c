#include <stdio.h>
#include <stdlib.h>

struct Student {
    int roll;
    char name[50];
    float marks1, marks2, marks3;
};

// Function to add record
void addRecord() {
    FILE *fp;
    struct Student s;

    fp = fopen("student.dat", "ab");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf("%s", s.name);

    printf("Enter marks of 3 subjects: ");
    scanf("%f %f %f", &s.marks1, &s.marks2, &s.marks3);

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("Record added successfully!\n");
}

// Function to display records
void displayRecords() {
    FILE *fp;
    struct Student s;

    fp = fopen("student.dat", "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("\nRoll: %d", s.roll);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f %.2f %.2f\n", s.marks1, s.marks2, s.marks3);
    }

    fclose(fp);
}

// Function to generate rank list
void rankList() {
    FILE *fp;
    struct Student s[100], tempS;
    float total[100], temp;
    int i = 0;

    fp = fopen("student.dat", "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&s[i], sizeof(s[i]), 1, fp)) {
        total[i] = s[i].marks1 + s[i].marks2 + s[i].marks3;
        i++;
    }

    fclose(fp);

    if (i == 0) {
        printf("No records to rank!\n");
        return;
    }

    for (int a = 0; a < i - 1; a++) {
        for (int b = 0; b < i - a - 1; b++) {
            if (total[b] < total[b + 1]) {
                temp = total[b];
                total[b] = total[b + 1];
                total[b + 1] = temp;

                tempS = s[b];
                s[b] = s[b + 1];
                s[b + 1] = tempS;
            }
        }
    }

    printf("\n--- Rank List ---\n");

    for (int k = 0; k < i; k++) {
        printf("\nRank %d", k + 1);
        printf("\nRoll: %d", s[k].roll);
        printf("\nName: %s", s[k].name);
        printf("\nTotal Marks: %.2f\n", total[k]);
    }
}

int main() {
    int choice;

    printf("Student Marks Management System\n");

    while (1) {
        printf("\n\n1. Add Record");
        printf("\n2. Display Records");
        printf("\n3. Rank List");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addRecord();
                break;
            case 2:
                displayRecords();
                break;
            case 3:
                rankList();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
