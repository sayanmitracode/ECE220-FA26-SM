/* mergeList, skeleton: merge two sorted lists into one, recursively, without allocating a node */
#include <stdio.h>

typedef struct nodeStruct Node;
struct nodeStruct {
    int data;
    Node *next;
};

Node *mergeList(Node *L1, Node *L2) {
    /* base cases: either L1 or L2 is NULL */



    /* recursive case 1: L1's head data is smaller */




    /* recursive case 2: otherwise */


}

void print_list(Node *head) {
    if (head == NULL)
        return;
    printf("%d ", head->data);
    print_list(head->next);
}

/* the lists of data_l1.asm and data_l2.asm: 1 -> 3 and 2 -> 4 */
Node l1[2] = { {1, &l1[1]}, {3, NULL} };
Node l2[2] = { {2, &l2[1]}, {4, NULL} };

int main() {
    Node *head = mergeList(&l1[0], &l2[0]);
    print_list(head);
    printf("\n");
    return 0;
}
