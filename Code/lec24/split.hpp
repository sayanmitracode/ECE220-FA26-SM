// split.hpp: bst<T> declarations only (definitions in split.cpp)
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
