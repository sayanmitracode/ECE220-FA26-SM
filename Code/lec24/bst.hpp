// bst.hpp: binary search tree as a class template
#include <iostream>
#include <vector>
using namespace std;

template <typename T>
struct node {
    T data;
    node<T> *left;
    node<T> *right;
};

template <typename T>
class bst {
  public:
    bst();
    ~bst();
    void insert(T data);
    node<T> *search(T data);
    vector<T> inorder();
    int countnodes();
    int height();
  private:
    node<T> *root_;
    node<T> *newnode(T data);
    void insert(T data, node<T> *root);
    node<T> *search(T data, node<T> *root);
    void inorder(node<T> *root, vector<T> &v);
    int countnodes(node<T> *root);
    int height(node<T> *root);
    void delete_tree(node<T> *root);
};

// ---- public: what main may call ----

template <typename T>
bst<T>::bst() {
    root_ = NULL;          // empty tree
}

template <typename T>
bst<T>::~bst() {
    cout << "~bst deletes:";
    delete_tree(root_);
    cout << endl;
}

template <typename T>
void bst<T>::insert(T data) {
    if (root_ == NULL)     // empty tree
        root_ = newnode(data);
    else
        insert(data, root_);
}

template <typename T>
node<T> *bst<T>::search(T data) {
    return search(data, root_);
}

template <typename T>
vector<T> bst<T>::inorder() {
    vector<T> v;           // starts empty
    inorder(root_, v);     // fills v
    return v;
}

template <typename T>
int bst<T>::countnodes() {
    return countnodes(root_);
}

template <typename T>
int bst<T>::height() {
    return height(root_);
}

// ---- private: the recursion ----

template <typename T>
node<T> *bst<T>::newnode(T data) {
    node<T> *n = new node<T>;
    n->data = data;
    n->left = NULL;
    n->right = NULL;
    return n;
}

// root is not NULL: look one level down
template <typename T>
void bst<T>::insert(T data, node<T> *root) {
    if (data == root->data)
        return;            // already in the tree
    if (data < root->data) {
        if (root->left == NULL)
            root->left = newnode(data);
        else
            insert(data, root->left);
    } else {
        if (root->right == NULL)
            root->right = newnode(data);
        else
            insert(data, root->right);
    }
}

template <typename T>
node<T> *bst<T>::search(T data, node<T> *root) {
    if (root == NULL || data == root->data)
        return root;
    if (data < root->data)
        return search(data, root->left);
    return search(data, root->right);
}

template <typename T>
void bst<T>::inorder(node<T> *root, vector<T> &v) {
    if (root == NULL)
        return;
    inorder(root->left, v);
    v.push_back(root->data);
    inorder(root->right, v);
}

template <typename T>
int bst<T>::countnodes(node<T> *root) {
    if (root == NULL)
        return 0;
    return 1 + countnodes(root->left)
             + countnodes(root->right);
}

// height counts edges: one node 0, empty tree -1
template <typename T>
int bst<T>::height(node<T> *root) {
    if (root == NULL)
        return -1;
    int lh = height(root->left);
    int rh = height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

// both subtrees first, then the root
template <typename T>
void bst<T>::delete_tree(node<T> *root) {
    if (root == NULL)
        return;
    delete_tree(root->left);
    delete_tree(root->right);
    cout << " " << root->data;
    delete root;
}
