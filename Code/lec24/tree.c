/* tree.c: main.cpp's tree, written in C as in Lecture 23 */
#include <stdio.h>
#include <stdlib.h>

typedef struct btNode node;
struct btNode {
    int data;
    node *left;
    node *right;
};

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

void inorder(node *root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf(" %d", root->data);
    inorder(root->right);
}

int countnodes(node *root) {
    if (root == NULL)
        return 0;
    return 1 + countnodes(root->left)
             + countnodes(root->right);
}

int height(node *root) {
    int lh, rh;
    if (root == NULL)
        return -1;
    lh = height(root->left);
    rh = height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

void delete_tree(node *root) {
    if (root == NULL)
        return;
    delete_tree(root->left);
    delete_tree(root->right);
    free(root);
}

int main() {
    node *root = NULL;
    insert(&root, 30);
    insert(&root, 20);
    insert(&root, 10);
    insert(&root, 15);
    insert(&root, 40);

    printf("nodes: %d\n", countnodes(root));
    printf("inorder:");
    inorder(root);
    printf("\n");
    printf("height: %d\n", height(root));
    delete_tree(root);
    return 0;
}
