/* Level-order (breadth-first) traversal with a queue */
#include <stdio.h>
#include <stdlib.h>

typedef struct btNode node;
struct btNode {
    int data;
    node *left;
    node *right;
};

/* queue of tree-node pointers on a linked list */
typedef struct qnodeStruct qnode;
struct qnodeStruct {
    node *tnode;
    qnode *next;
};
qnode *front = NULL;   /* dequeue from here */
qnode *end = NULL;     /* enqueue here      */

void enqueue(node *t) {
    qnode *q = (qnode *)malloc(sizeof(qnode));
    if (q == NULL) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    q->tnode = t;
    q->next = NULL;
    if (front == NULL)
        front = q;
    else
        end->next = q;
    end = q;
}

/* call only when the queue is not empty */
node *dequeue() {
    qnode *q = front;
    node *t = q->tnode;
    front = front->next;
    if (front == NULL)
        end = NULL;
    free(q);
    return t;
}

void levelorder(node *root) {
    node *cur;
    if (root == NULL)
        return;
    enqueue(root);
    while (front != NULL) {
        cur = dequeue();
        printf("%d ", cur->data);
        if (cur->left != NULL)
            enqueue(cur->left);
        if (cur->right != NULL)
            enqueue(cur->right);
    }
}

node *newnode(int data) {
    node *n = (node *)malloc(sizeof(node));
    if (n == NULL) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    n->data = data;
    n->left = NULL;
    n->right = NULL;
    return n;
}

void insert(node **root, int data) {
    if (*root == NULL) {
        *root = newnode(data);
        return;
    }
    if (data < (*root)->data)
        insert(&(*root)->left, data);
    else if (data > (*root)->data)
        insert(&(*root)->right, data);
}

void delete_tree(node *root) {
    if (root == NULL)
        return;
    delete_tree(root->left);
    delete_tree(root->right);
    free(root);
}

int main() {
    int keys[9] = {50, 30, 70, 20, 40,
                   60, 80, 35, 45};
    node *root = NULL;
    int i;

    for (i = 0; i < 9; i++)
        insert(&root, keys[i]);

    printf("levelorder: ");
    levelorder(root);
    printf("\n");

    delete_tree(root);
    return 0;
}
