#ifndef STUDENT_H
#define STUDENT_H

#define NAME_LEN 50

typedef struct student
{
    int roll;
    char name[NAME_LEN];
    float percentage;
    struct student *next;
} ST;

extern ST *head;

void stud_add(void);
void stud_del(void);
void stud_show(void);
void stud_mod(void);
void stud_save(void);
void stud_load(void);
void stud_sort(void);
void free_list(void);

int read_int(const char *prompt);
float read_float(const char *prompt);
void read_string(const char *prompt, char *buffer, int size);

#endif
