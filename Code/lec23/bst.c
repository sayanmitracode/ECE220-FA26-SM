/* Binary search tree: build, traverse, search, measure */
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

void preorder(node *root) {
    if (root == NULL)
        return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void inorder(node *root) {
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void postorder(node *root) {
    if (root == NULL)
        return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

node *search(node *root, int data) {
    if (root == NULL)
        return NULL;   /* base: not found */
    if (data == root->data)
        return root;   /* base: found */
    if (data < root->data)
        return search(root->left, data);
    else
        return search(root->right, data);
}

node *find_min(node *root) {
    if (root == NULL || root->left == NULL)
        return root;
    return find_min(root->left);
}

node *find_max(node *root) {
    if (root == NULL || root->right == NULL)
        return root;
    return find_max(root->right);
}

int leaf_count(node *root) {
    if (root == NULL)
        return 0;      /* base: empty tree */
    if (root->left == NULL && root->right == NULL)
        return 1;      /* base: a leaf */
    return leaf_count(root->left)
         + leaf_count(root->right);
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
    node *root = NULL;  /* empty tree */
    int sorted[9] = {20, 30, 35, 40, 45,
                     50, 60, 70, 80};
    node *chain = NULL;
    node *hit;
    int i;

    for (i = 0; i < 9; i++)
        insert(&root, keys[i]);

    printf("preorder:   ");
    preorder(root);
    printf("\ninorder:    ");
    inorder(root);
    printf("\npostorder:  ");
    postorder(root);
    printf("\n");

    hit = search(root, 45);
    if (hit != NULL)
        printf("search 45:  found %d\n", hit->data);
    hit = search(root, 65);
    if (hit == NULL)
        printf("search 65:  not found\n");

    printf("find_min:   %d\n", find_min(root)->data);
    printf("find_max:   %d\n", find_max(root)->data);
    printf("leaf_count: %d\n", leaf_count(root));
    printf("height:     %d\n", height(root));

    /* the same nine values, inserted in increasing order */
    for (i = 0; i < 9; i++)
        insert(&chain, sorted[i]);
    printf("height, sorted inserts: %d\n", height(chain));

    delete_tree(root);
    delete_tree(chain);
    return 0;
}
