#include <stdio.h>
#include <stdlib.h>
#include "student.h"

void stud_add(void)
{
    ST *new_node, *temp;
    int roll;
    char choice;

    do
    {
        /* Find the smallest available positive roll number. */
        roll = 1;
        while (1)
        {
            int found = 0;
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

            if (!found)
                break;

            roll++;
        }

        new_node = (ST *)malloc(sizeof(ST));
        if (new_node == NULL)
        {
            printf("Memory allocation failed.\n");
            return;
        }

        new_node->roll = roll;
        read_string("Enter student name: ", new_node->name, NAME_LEN);

        do
        {
            new_node->percentage =
                read_float("Enter percentage (0 to 100): ");

            if (new_node->percentage < 0 ||
                new_node->percentage > 100)
                printf("Percentage must be between 0 and 100.\n");

        } while (new_node->percentage < 0 ||
                 new_node->percentage > 100);

        new_node->next = NULL;

        if (head == NULL)
            head = new_node;
        else
        {
            temp = head;
            while (temp->next != NULL)
                temp = temp->next;

            temp->next = new_node;
        }

        printf("Record added successfully. Roll number = %d\n", roll);

        printf("\nDo you want to add another record (y/n)? ");
        scanf(" %c", &choice);
        while (getchar() != '\n')
            ;

    } while (choice == 'y' || choice == 'Y');
}
