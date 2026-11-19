// split_main.cpp: bst<int> and bst<char> with the split layout
// g++ split_main.cpp split.cpp  -> link error for bst<char>
#include "split.hpp"

int main() {
    bst<int> nums;
    bst<char> letters;
    nums.insert(50);
    letters.insert('I');
    cout << nums.countnodes() << " "
         << letters.countnodes() << endl;
    return 0;
}
