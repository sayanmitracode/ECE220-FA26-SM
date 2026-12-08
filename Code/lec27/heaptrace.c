/* heaptrace.c: three blocks, two frees; trace the heap */
#include <stdio.h>
#include <stdlib.h>

int main() {
    int *p, *q;
    p = (int *)malloc(3 * sizeof(int)); /* A */
    q = p;
    p[0] = 220;
    p = (int *)malloc(sizeof(int));     /* B */
    *p = q[0] + 1;
    q = (int *)malloc(sizeof(int));     /* C */
    *q = *p + 1;
    printf("%d %d\n", *p, *q);
    free(p);
    free(q);
    return 0;
}
