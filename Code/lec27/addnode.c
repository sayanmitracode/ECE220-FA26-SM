/* addnode.c: four calls of add_node(&head, ...) on the sorted list of llist.c */
#include <stdio.h>
#include <stdlib.h>

typedef struct studentStruct Node;
struct studentStruct {
    int   UIN;
    float GPA;
    Node *next;
};

/* print every node: this one, then the rest of the list */
void print_list(Node *head) {
    if (head == NULL)
        return;
    printf("%d %.2f\n",
           head->UIN, head->GPA);
    print_list(head->next);
}

/* add a new node to the sorted list at the correct location */
void add_node(Node **list,
              int new_UIN, float new_GPA) {
    Node *new_node;
    /* base case 1: insert new node at 'head' */
    if (*list == NULL || (*list)->UIN > new_UIN) {
        new_node = (Node *)malloc(sizeof(Node));
        if (new_node == NULL) return;
        new_node->UIN = new_UIN;
        new_node->GPA = new_GPA;
        new_node->next = *list;
        *list = new_node;
        return;
    }
    /* base case 2: UIN already exists */
    if ((*list)->UIN == new_UIN) return;
    /* recursive case: the remaining list */
    add_node(&(*list)->next, new_UIN, new_GPA);
}

/* free every node: the rest of the list first, then this one */
void free_list(Node *head) {
    if (head == NULL)
        return;
    free_list(head->next);
    free(head);
}

int main() {
    Node *head = NULL;

    add_node(&head, 246813579, 3.52);  /* Robin */
    add_node(&head, 123456789, 3.89);  /* Jamie */
    add_node(&head, 987654321, 3.98);  /* Alex  */
    add_node(&head, 246813579, 3.00);  /* Robin */
    print_list(head);
    free_list(head);
    return 0;
}
