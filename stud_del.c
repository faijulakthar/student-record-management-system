#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

void stud_del(void)
{
    char choice, name[NAME_LEN];
    int roll, found = 0;
    ST *temp, *prev;

    if (head == NULL)
    {
        printf("No records to delete.\n");
        return;
    }

    printf("\nR/r : Delete using Roll Number\n");
    printf("N/n : Delete using Name\n");
    printf("Enter Your Choice: ");
    scanf(" %c", &choice);
    while (getchar() != '\n')
        ;

    if (choice == 'R' || choice == 'r')
        roll = read_int("Enter roll number to delete: ");
    else if (choice == 'N' || choice == 'n')
    {
        read_string("Enter student name: ", name, NAME_LEN);

        printf("\nMatching records:\n");
        printf("---------------------------------------------\n");
        printf("Roll No     Name                 Percentage\n");
        printf("---------------------------------------------\n");

        temp = head;
        while (temp != NULL)
        {
            if (strcmp(temp->name, name) == 0)
            {
                printf("%-11d %-20s %.2f\n",
                       temp->roll, temp->name, temp->percentage);
                found = 1;
            }
            temp = temp->next;
        }

        if (!found)
        {
            printf("No matching name found.\n");
            return;
        }

        roll = read_int("Enter the roll number to delete: ");
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    temp = head;
    prev = NULL;

    while (temp != NULL && temp->roll != roll)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Roll number not found.\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Record deleted successfully.\n");
}
