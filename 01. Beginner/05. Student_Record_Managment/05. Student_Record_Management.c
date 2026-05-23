#include <stdio.h>
#include <string.h>

struct Student
{
    int roll;
    char name[50];
    float marks;
};

struct Student s[100];
int count = 0;

// Function to add student
void addStudent()
{
    printf("\nEnter Roll Number : ");
    scanf("%d", &s[count].roll);

    printf("ENter Name: ");
    scanf("%s", &s[count].name);

    printf("Enter Marks: ");
    scanf("%f", &s[count].marks);

    count++;
    printf("Student added successfully!\n");
}

// Function to display student
void displayStudents()
{
    int i;

    if (count == 0)
    {
        printf("\nNo student records found.\n");
        // return 0;
    }

    printf("\n---- Students Record ---\n");
    for (i = 0; i < count; i++)
    {
        printf("Roll: %d\n", s[i].roll);
        printf("Name: %s\n", s[i].name);
        printf("Marks: %f\n", s[i].marks);
    }
}

// Function to search student
void searchStudent()
{
    int searchRoll, i, found = 0;

    printf("\nEnter Roll Number for Search: ");
    scanf("%d", &searchRoll);

    for (i = 0; i < count; i++)
    {
        if (s[i].roll == searchRoll)
        {
            printf("\nStudent Found:\n");
            printf("Roll: %d\n", s[i].roll);
            printf("Name: %s\n", s[i].name);
            printf("Marks: %f\n", s[i].marks);
        }

        found =1;
        break;
    }
    if (found == 0)
    {
        printf("Student not found.\n");
    }
}

// Main function
int main()
{
    int choice;

    do {
            printf("\n==== Student Record Management ====\n");
            printf("1. Add Student\n");
            printf("2. Display Students\n");
            printf("3. Search Student\n");
    
            printf("\nEnter your Choice: ");
            scanf("%d", &choice);
    
            switch (choice)
            {
                case 1:
                    addStudent();
                    break;
                case 2:
                    displayStudents();
                    break;
                case 3:
                    searchStudent();
                    break;
                case 4:
                    printf("\nExiting program. Thank YOu!\n\n");
                    break;
                default:
                    printf("\nInvalid Choice! Try Again.\n\n");
        }
    }while (choice != 4);
            return 0;
}
