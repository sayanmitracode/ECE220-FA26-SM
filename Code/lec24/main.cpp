// main.cpp: build a BST of int with the class template bst<T>
#include "bst.hpp"

int main() {
    bst<int> tree1;
    tree1.insert(30);
    tree1.insert(20);
    tree1.insert(10);
    tree1.insert(15);
    tree1.insert(40);

    cout << "nodes: " << tree1.countnodes() << endl;
    vector<int> v = tree1.inorder();
    cout << "inorder:";
    for (auto it = v.begin(); it != v.end(); it++)
        cout << " " << *it;
    cout << endl;
    cout << "height: " << tree1.height() << endl;
    return 0;
}
