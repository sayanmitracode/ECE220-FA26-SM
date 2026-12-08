// letters.cpp: bst<char> from bst.hpp, fed the characters of "ECE220"
#include "bst.hpp"

int main() {
    const char *s = "ECE220";
    bst<char> t;
    for (int i = 0; s[i] != '\0'; i++)
        t.insert(s[i]);
    cout << t.countnodes() << " nodes, height ";
    cout << t.height() << endl;
    vector<char> v = t.inorder();
    for (auto it = v.begin(); it != v.end(); ++it)
        cout << *it << " ";
    cout << endl;
    if (t.search('2') != NULL)
        cout << "found 2" << endl;
    return 0;
}
