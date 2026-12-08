/* structs.c: sizes and offsets of the roster struct, and padding */
#include <stdio.h>
#include <stddef.h>     /* offsetof */

typedef struct StudentStruct {
    char  Name[100];
    int   UIN;
    float GPA;
} student;
typedef struct { char g; int UIN; char s; } recA;
typedef struct { int UIN; char g; char s; } recB;

student ece220[200];

int main() {
    student *p = &ece220[3];
    printf("%lu ", sizeof(student));
    printf("%lu\n", sizeof(ece220));
    printf("%lu\n", offsetof(student, GPA));
    printf("%ld\n", (long)(p - ece220));
    printf("%lu ", sizeof(recA));
    printf("%lu\n", sizeof(recB));
    printf("%lu\n", sizeof(p));
    return 0;
}
