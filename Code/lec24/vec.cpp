// vec.cpp: the library's vector<int>, an array that grows
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> v {1, 3, 5, 7};
    v.push_back(9);
    for (size_t i = 0; i < v.size(); i++)
        cout << v[i] << " ";
    cout << endl;
    for (auto it = v.begin(); it != v.end(); it++)
        cout << *it << " ";
    cout << endl;
    return 0;
}
