/* Tree terminology: depth, height, kind, parent of every node */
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

/* height counts edges: one node 0, empty tree -1 */
int height(node *root) {
    int lh, rh;
    if (root == NULL)
        return -1;     /* base: empty tree */
    if (root->left == NULL && root->right == NULL)
        return 0;      /* base: a leaf */
    lh = height(root->left);
    rh = height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

/* number of NULL pointers stored in the tree */
int null_count(node *root) {
    if (root == NULL)
        return 1;
    return null_count(root->left)
         + null_count(root->right);
}

/* one line per node, in pre-order; depth = edges from the root */
void report(node *root, node *parent, int depth) {
    if (root == NULL)
        return;
    printf("%4d %6d %7d   ", root->data, depth, height(root));
    if (root->left == NULL && root->right == NULL)
        printf("leaf      ");
    else
        printf("internal  ");
    if (parent == NULL)
        printf("none (root)\n");
    else
        printf("%d\n", parent->data);
    report(root->left, root, depth + 1);
    report(root->right, root, depth + 1);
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

    printf("node  depth  height   kind      parent\n");
    report(root, NULL, 0);
    printf("height of the tree: %d\n", height(root));
    printf("NULL pointers:      %d\n", null_count(root));

    delete_tree(root);
    return 0;
}
