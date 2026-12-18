#include <stdio.h>
#include <string.h>
#include "student.h"

void stud_mod(void)
{
    char search_choice, modify_choice, name[NAME_LEN];
    float percentage;
    int roll = -1, found = 0;
    ST *temp;

    if (head == NULL)
    {
        printf("No records to modify.\n");
        return;
    }

    printf("\nR/r : Search by Roll Number\n");
    printf("N/n : Search by Name\n");
    printf("P/p : Search by Percentage\n");
    printf("Enter Your Choice: ");
    scanf(" %c", &search_choice);
    while (getchar() != '\n')
        ;

    if (search_choice == 'R' || search_choice == 'r')
    {
        roll = read_int("Enter roll number: ");
        temp = head;
        while (temp != NULL)
        {
            if (temp->roll == roll)
            {
                found = 1;
                break;
            }
            temp = temp->next;
        }
    }
    else if (search_choice == 'N' || search_choice == 'n')
    {
        read_string("Enter name: ", name, NAME_LEN);
        temp = head;

        while (temp != NULL)
        {
            if (strcmp(temp->name, name) == 0)
            {
                printf("Roll: %d  Name: %s  Percentage: %.2f\n",
                       temp->roll, temp->name, temp->percentage);
                found = 1;
            }
            temp = temp->next;
        }

        if (found)
            roll = read_int("Enter the roll number to modify: ");
    }
    else if (search_choice == 'P' || search_choice == 'p')
    {
        percentage = read_float("Enter percentage: ");
        temp = head;

        while (temp != NULL)
        {
            if (temp->percentage == percentage)
            {
                printf("Roll: %d  Name: %s  Percentage: %.2f\n",
                       temp->roll, temp->name, temp->percentage);
                found = 1;
            }
            temp = temp->next;
        }

        if (found)
            roll = read_int("Enter the roll number to modify: ");
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    if (!found)
    {
        printf("No matching record found.\n");
        return;
    }

    temp = head;
    while (temp != NULL && temp->roll != roll)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Selected roll number not found.\n");
        return;
    }

    printf("\nN/n : Modify Name\n");
    printf("P/p : Modify Percentage\n");
    printf("Enter Your Choice: ");
    scanf(" %c", &modify_choice);
    while (getchar() != '\n')
        ;

    if (modify_choice == 'N' || modify_choice == 'n')
    {
        read_string("Enter new name: ", temp->name, NAME_LEN);
        printf("Name modified successfully.\n");
    }
    else if (modify_choice == 'P' || modify_choice == 'p')
    {
        do
        {
            temp->percentage =
                read_float("Enter new percentage (0 to 100): ");

            if (temp->percentage < 0 || temp->percentage > 100)
                printf("Percentage must be between 0 and 100.\n");

        } while (temp->percentage < 0 || temp->percentage > 100);

        printf("Percentage modified successfully.\n");
    }
    else
        printf("Invalid choice.\n");
}
