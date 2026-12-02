
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

struct Student
{
    int id;
    char name[50];
    int age;
    char department[30];
    float marks;
};

struct Student students[MAX];
int count = 0;

void loadData()
{
    FILE *fp = fopen("students.dat", "rb");

    if(fp == NULL)
        return;

    count = fread(students, sizeof(struct Student), MAX, fp);

    fclose(fp);
}

void saveData()
{
    FILE *fp = fopen("students.dat", "wb");

    if(fp == NULL)
    {
        printf("\nFile opening error!\n");
        return;
    }

    fwrite(students, sizeof(struct Student), count, fp);

    fclose(fp);
}

int searchStudent(int id)
{
    for(int i = 0; i < count; i++)
    {
        if(students[i].id == id)
            return i;
    }

    return -1;
}

void addStudent()
{
    if(count >= MAX)
    {
        printf("\nStudent limit reached!\n");
        return;
    }

    int id;

    printf("\nEnter Student ID: ");
    scanf("%d", &id);

    if(searchStudent(id) != -1)
    {
        printf("\nStudent ID already exists!\n");
        return;
    }

    students[count].id = id;

    printf("Enter Name: ");
    scanf(" %49[^\n]", students[count].name);

    printf("Enter Age: ");
    scanf("%d", &students[count].age);

    printf("Enter Department: ");
    scanf(" %29[^\n]", students[count].department);

    printf("Enter Marks: ");
    scanf("%f", &students[count].marks);

    if(students[count].marks < 0 || students[count].marks > 100)
    {
        printf("\nInvalid marks! Enter marks between 0 and 100.\n");
        return;
    }

    count++;

    saveData();

    printf("\nStudent added successfully!\n");
}

void displayStudents()
{
    if(count == 0)
    {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    printf("%-10s %-20s %-8s %-15s %-10s\n",
           "ID", "Name", "Age", "Department", "Marks");

    for(int i = 0; i < count; i++)
    {
        printf("%-10d %-20s %-8d %-15s %-10.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].department,
               students[i].marks);
    }
}

void searchByID()
{
    int id;

    printf("\nEnter Student ID: ");
    scanf("%d", &id);

    int pos = searchStudent(id);

    if(pos == -1)
    {
        printf("\nStudent not found!\n");
        return;
    }

    printf("\nStudent Found!\n");

    printf("ID         : %d\n", students[pos].id);
    printf("Name       : %s\n", students[pos].name);
    printf("Age        : %d\n", students[pos].age);
    printf("Department : %s\n", students[pos].department);
    printf("Marks      : %.2f\n", students[pos].marks);
}

void updateStudent()
{
    int id;

    printf("\nEnter Student ID to Update: ");
    scanf("%d", &id);

    int pos = searchStudent(id);

    if(pos == -1)
    {
        printf("\nStudent not found!\n");
        return;
    }

    printf("\nEnter New Name: ");
    scanf(" %49[^\n]", students[pos].name);

    printf("Enter New Age: ");
    scanf("%d", &students[pos].age);

    printf("Enter New Department: ");
    scanf(" %29[^\n]", students[pos].department);

    printf("Enter New Marks: ");
    scanf("%f", &students[pos].marks);

    if(students[pos].marks < 0 || students[pos].marks > 100)
    {
        printf("\nInvalid marks!\n");
        return;
    }

    saveData();

    printf("\nStudent Updated Successfully!\n");
}

void deleteStudent()
{
    int id;

    printf("\nEnter Student ID to Delete: ");
    scanf("%d", &id);

    int pos = searchStudent(id);

    if(pos == -1)
    {
        printf("\nStudent not found!\n");
        return;
    }

    for(int i = pos; i < count - 1; i++)
    {
        students[i] = students[i + 1];
    }

    count--;

    saveData();

    printf("\nStudent Deleted Successfully!\n");
}

void calculateResult()
{
    int id;

    printf("\nEnter Student ID: ");
    scanf("%d", &id);

    int pos = searchStudent(id);

    if(pos == -1)
    {
        printf("\nStudent not found!\n");
        return;
    }

    float marks = students[pos].marks;

    printf("\n========== RESULT ==========\n");

    printf("Student Name : %s\n", students[pos].name);
    printf("Marks        : %.2f\n", marks);

    if(marks >= 80)
        printf("Grade        : A+\n");
    else if(marks >= 70)
        printf("Grade        : A\n");
    else if(marks >= 60)
        printf("Grade        : A-\n");
    else if(marks >= 50)
        printf("Grade        : B\n");
    else if(marks >= 40)
        printf("Grade        : C\n");
    else if(marks >= 33)
        printf("Grade        : D\n");
    else
        printf("Grade        : F\n");
}

int main()
{
    int choice;

    loadData();

    while(1)
    {
        printf("\n\n====================================\n");
        printf("       STUDENT MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Calculate Result\n");
        printf("7. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchByID();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                calculateResult();
                break;

            case 7:
                saveData();
                printf("\nThank You!\n");
                exit(0);

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }
    }

    return 0;
}
