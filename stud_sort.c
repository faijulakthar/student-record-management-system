#include <stdio.h>
#include <string.h>
#include "student.h"

void stud_sort(void)
{
    char choice;
    ST *i, *j;
    int temp_roll, should_swap;
    float temp_percentage;
    char temp_name[NAME_LEN];

    if (head == NULL || head->next == NULL)
    {
        printf("Not enough records to sort.\n");
        return;
    }

    printf("\nN/n : Sort by Name\n");
    printf("P/p : Sort by Percentage\n");
    printf("Enter Your Choice: ");
    scanf(" %c", &choice);
    while (getchar() != '\n')
        ;

    if (choice != 'N' && choice != 'n' &&
        choice != 'P' && choice != 'p')
    {
        printf("Invalid choice.\n");
        return;
    }

    for (i = head; i != NULL; i = i->next)
    {
        for (j = i->next; j != NULL; j = j->next)
        {
            should_swap = 0;

            if ((choice == 'N' || choice == 'n') &&
                strcmp(i->name, j->name) > 0)
                should_swap = 1;

            if ((choice == 'P' || choice == 'p') &&
                i->percentage > j->percentage)
                should_swap = 1;

            if (should_swap)
            {
                temp_roll = i->roll;
                i->roll = j->roll;
                j->roll = temp_roll;

                temp_percentage = i->percentage;
                i->percentage = j->percentage;
                j->percentage = temp_percentage;

                strcpy(temp_name, i->name);
                strcpy(i->name, j->name);
                strcpy(j->name, temp_name);
            }
        }
    }

    printf("Records sorted successfully.\n");
}
