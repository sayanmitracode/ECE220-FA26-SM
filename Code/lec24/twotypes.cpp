// twotypes.cpp: one class template, a tree of int and a tree of char
#include "bst.hpp"

// print size, height and the in-order sequence
template <typename T>
void show(bst<T> &t) {
    vector<T> v = t.inorder();
    cout << t.countnodes() << " nodes, height "
         << t.height() << ":";
    for (auto it = v.begin(); it != v.end(); it++)
        cout << " " << *it;
    cout << endl;
}

int main() {
    int keys[9] = {50, 30, 70, 20, 40,
                   60, 80, 35, 45};
    const char *word = "ILLINOIS";
    bst<int> nums;
    bst<char> letters;

    for (int i = 0; i < 9; i++)
        nums.insert(keys[i]);
    for (int i = 0; word[i] != '\0'; i++)
        letters.insert(word[i]);

    show(nums);
    show(letters);
    if (nums.search(65) == NULL)
        cout << "65 not found" << endl;
    cout << "sizeof: " << sizeof(nums) << " "
         << sizeof(letters) << endl;
    return 0;
}
