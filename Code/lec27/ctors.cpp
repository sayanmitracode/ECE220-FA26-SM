// ctors.cpp: when do constructors and destructors run? Each prints.
#include <iostream>
using namespace std;

class Rectangle {
    int width_, height_;
  public:
    Rectangle();
    Rectangle(int, int);
    ~Rectangle();
    int area() const { return width_ * height_; }
};

Rectangle::Rectangle() {
    width_ = 0;
    height_ = 0;
    cout << "construct 0x0" << endl;
}

Rectangle::Rectangle(int w, int h) {
    width_ = w;
    height_ = h;
    cout << "construct " << w << "x" << h << endl;
}

Rectangle::~Rectangle() {
    cout << "destruct " << width_ << "x"
         << height_ << endl;
}

int main() {
    Rectangle a(3, 4);
    Rectangle *p = new Rectangle(2, 5);
    {
        Rectangle b;
        Rectangle c(1, 1);
    }
    delete p;
    cout << "end of main" << endl;
    return 0;
}
