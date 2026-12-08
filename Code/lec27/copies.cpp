// copies.cpp: when does the copy constructor run? Person keeps its name on the heap.
#include <iostream>
#include <cstring>
using namespace std;

class Person {
    char *name_;
  public:
    Person(const char *name) {
        name_ = new char[48];
        strcpy(name_, name);
    }
    Person(const Person &p) {  // deep copy
        name_ = new char[48];
        strcpy(name_, p.name_);
        cout << "copy " << name_ << endl;
    }
    ~Person() {
        cout << "delete " << name_ << endl;
        delete[] name_;
    }
    void setName(const char *n) { strcpy(name_, n); }
    void show() const { cout << name_ << endl; }
};

void show_val(Person p) { p.show(); }
void show_ref(const Person &p) { p.show(); }

int main() {
    Person p1("Jamie");
    show_val(p1);
    show_ref(p1);
    Person p2 = p1;
    p2.setName("Alex");
    p1.show();
    return 0;
}
