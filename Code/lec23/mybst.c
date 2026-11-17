#include<stdio.h>
#include<stdlib.h>

typedef struct NodeStruct Node;

struct NodeStruct{
    int data;
    Node *left;
    Node *right;
};

Node * makeNewNode(int data){
    Node * new = (Node *)malloc(sizeof(Node));
    if (new == NULL){
        printf("\n Not able to make new node \n");
        return NULL;
    }
    new->data = data;
    new->left = NULL;
    new->right = NULL;
    // printf("\n Made new node \n");
    return new;
}

void insert(Node ** root, int val){
    if (*root ==NULL){
        *root = makeNewNode(val);
    }
    else
    {
        if (val <= (*root)->data)
            insert(&(*root)->left,val);
        else 
            insert(&(*root)->right, val);
    }
}

void inorder(Node *root){
    if (root == NULL)
        return;
    else
    {
        inorder(root->left);
        printf (" %d ", root->data);
        inorder(root->right);
    }
}

void preorder(Node *root){
    if (root == NULL)
        return;
    else
    {
        printf (" %d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node *root){
    if (root == NULL)
        return;
    else
    {
        printf (" %d ", root->data);
        postorder(root->left);
        postorder(root->right);
    }
}

int countNodes(Node * root){
    if (root==NULL)
        return 0;
    else
        return countNodes(root->left) + countNodes(root->right) + 1;
}

int countLeaves(Node * root){
    if (root==NULL)
        return 0;
    else if (root->left == NULL && root->right == NULL)
        return 1;
    else
        return countLeaves(root->left) + countLeaves(root->right);
}

void deltree(Node * root){
    if (root == NULL)
        return;
    deltree(root->left);
    deltree(root->right);
    free(root);
}

int height(Node * root){
    int lh, rh;
    if (root == NULL)
        return -1;
    if (root->left == NULL && root->right == NULL)
        return 0;      /* base: a leaf */
    else{
        lh = height(root->left);
        rh = height(root->right);
        return 1 + ((lh>rh)? lh: rh);
    }
}

int main(){
    int keys[10] = {50,30, 70, 20,40, 60,80, 35, 45,85}; 
    Node * root = NULL; 
    Node * new;
    for (int i=0;i<10;i++){
        insert(&root, keys[i]);
    }
    printf (" \n Preorder");
    preorder(root);
    printf (" \n Inorder");
    inorder(root);
    printf (" \n Postorder");
    postorder(root);
    printf(" \n countNodes: %d", countNodes(root));
    printf(" \n countLeaves: %d", countLeaves(root));

    deltree(root);
    return 0;
}