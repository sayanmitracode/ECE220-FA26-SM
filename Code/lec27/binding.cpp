// binding.cpp: name() is not virtual, area() is; which runs?
#include <iostream>
using namespace std;

class Shape {
  protected:
    double width_, height_;
  public:
    Shape(double a, double b) {
        width_ = a; height_ = b;
    }
    const char *name() { return "Shape"; }
    virtual double area() { return 0; }
};

class Rectangle : public Shape {
  public:
    Rectangle(double a, double b) : Shape(a, b) {}
    const char *name() { return "Rectangle"; }
    double area() { return width_ * height_; }
};

class Triangle : public Shape {
  public:
    Triangle(double a, double b) : Shape(a, b) {}
    const char *name() { return "Triangle"; }
    double area() { return width_ * height_ / 2; }
};

int main() {
    Rectangle rec(3, 5);
    Triangle tri(4, 5);
    Shape *s[2] = {&rec, &tri};
    for (int i = 0; i < 2; i++) {
        cout << s[i]->name() << " ";
        cout << s[i]->area() << endl;
    }
    cout << rec.name() << " ";
    cout << rec.area() << endl;
    return 0;
}
