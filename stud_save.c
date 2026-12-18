#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

typedef struct
{
    int roll;
    char name[NAME_LEN];
    float percentage;
} FILE_RECORD;

void stud_save(void)
{
    FILE *fp = fopen("student.dat", "wb");
    ST *temp;
    FILE_RECORD record;

    if (fp == NULL)
    {
        printf("Unable to open student.dat for saving.\n");
        return;
    }

    temp = head;
    while (temp != NULL)
    {
        record.roll = temp->roll;
        strcpy(record.name, temp->name);
        record.percentage = temp->percentage;

        if (fwrite(&record, sizeof(record), 1, fp) != 1)
        {
            printf("Error while saving records.\n");
            fclose(fp);
            return;
        }
        temp = temp->next;
    }

    fclose(fp);
    printf("All records saved in student.dat.\n");
}

void stud_load(void)
{
    FILE *fp = fopen("student.dat", "rb");
    FILE_RECORD record;
    ST *new_node, *last = NULL;

    if (fp == NULL)
        return;

    while (fread(&record, sizeof(record), 1, fp) == 1)
    {
        new_node = (ST *)malloc(sizeof(ST));
        if (new_node == NULL)
        {
            printf("Memory allocation failed while loading.\n");
            break;
        }

        new_node->roll = record.roll;
        strcpy(new_node->name, record.name);
        new_node->percentage = record.percentage;
        new_node->next = NULL;

        if (head == NULL)
            head = new_node;
        else
            last->next = new_node;

        last = new_node;
    }

    fclose(fp);
}

void free_list(void)
{
    ST *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void read_string(const char *prompt, char *buffer, int size)
{
    int ch;
    size_t len;

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL)
    {
        buffer[0] = '\0';
        return;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n')
        buffer[len - 1] = '\0';
    else
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
}

int read_int(const char *prompt)
{
    int value, ch;

    printf("%s", prompt);
    while (scanf("%d", &value) != 1)
    {
        printf("Enter a valid integer: ");
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }

    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
    return value;
}

float read_float(const char *prompt)
{
    float value;
    int ch;

    printf("%s", prompt);
    while (scanf("%f", &value) != 1)
    {
        printf("Enter a valid number: ");
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }

    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
    return value;
}
