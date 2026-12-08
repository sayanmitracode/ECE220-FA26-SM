/* pathsum.c: is there a root-to-leaf path whose data sum to target? */
#include <stdio.h>
#include <stdlib.h>

typedef struct btNode node;
struct btNode {
    int data;
    node *left;
    node *right;
};

/* allocate a node that has no children */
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

/* walk down to a NULL pointer, hang the node there */
void insert(node **root, int data) {
    if (*root == NULL) {
        *root = newnode(data);
        return;
    }
    if (data < (*root)->data)
        insert(&(*root)->left, data);
    else if (data > (*root)->data)
        insert(&(*root)->right, data);
    /* equal: already in the tree, do nothing */
}

int calls = 0;    /* counts calls of path_sum */

/* return 1 if a root-to-leaf path sums to target, else 0 */
int path_sum(node *root, int target) {
    calls++;
    /* base case: if root is NULL, return false */
    if (root == NULL)
        return 0;
    /* check if current node is a leaf */
    if (root->left == NULL && root->right == NULL)
        return root->data == target;
    /* recursively call on left and right subtrees */
    target = target - root->data;
    return path_sum(root->left, target) ||
           path_sum(root->right, target);
}

/* free both subtrees first, then the root */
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
    int targets[4] = {165, 200, 80, 120};
    node *root = NULL;
    int i, found;

    for (i = 0; i < 9; i++)
        insert(&root, keys[i]);
    for (i = 0; i < 4; i++) {
        calls = 0;
        found = path_sum(root, targets[i]);
        printf("path_sum(root, %d) = %d, %d calls\n",
               targets[i], found, calls);
    }
    delete_tree(root);
    return 0;
}
