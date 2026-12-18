#include <stdio.h>
#include "student.h"

void stud_show(void)
{
    ST *temp = head;

    if (head == NULL)
    {
        printf("No student records available.\n");
        return;
    }

    printf("\n----------------------------------------------------------\n");
    printf("| %-10s | %-25s | %12s |\n", "Roll No", "Name", "Percentage");
    printf("----------------------------------------------------------\n");

    while (temp != NULL)
    {
        printf("|     %-6d | %-25.25s |    %-9.2f |\n",
               temp->roll, temp->name, temp->percentage);
        temp = temp->next;
    }

    printf("----------------------------------------------------------\n");
}
