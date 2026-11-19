// copybug.cpp: passing a bst by value copies only the pointer root_
#include "bst.hpp"

// t is a copy of the caller's tree: a second bst<int> object
int count(bst<int> t) {
    return t.countnodes();
}   // t's destructor runs here

int main() {
    bst<int> tree1;
    tree1.insert(30);
    tree1.insert(20);
    cout << "nodes: " << count(tree1) << endl;
    return 0;
}   // tree1's destructor runs here
