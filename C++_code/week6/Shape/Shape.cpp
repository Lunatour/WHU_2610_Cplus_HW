#include <iostream>
#include <iomanip>
using namespace std;

const double PI = 3.14159265358979323846;

// ================= 基类 Shape =================
class Shape {
public:
    Shape() {}
    virtual ~Shape() {}                       // 虚析构，保证派生类正确析构

    virtual double getArea() const = 0;       // 纯虚函数：计算面积
    virtual const char* getName() const = 0;  // 纯虚函数：返回类型名

    // 统一输出接口（非虚函数，内部调用虚函数实现多态）
    void show() const {
        cout << getName() << " 's area is "
             << fixed << setprecision(2) << getArea() << endl;
    }
};

// ================= 派生类 Rectangle =================
class Rectangle : public Shape {
protected:                       // 用 protected，方便派生类 Square 直接访问
    double width;
    double height;

public:
    Rectangle(double w = 0.0, double h = 0.0) : width(w), height(h) {}

    double getArea() const override { return width * height; }
    const char* getName() const override { return "Rectangle"; }

    double getWidth()  const { return width; }
    double getHeight() const { return height; }
    void setSize(double w, double h) { width = w; height = h; }
};

// ================= 派生类 Circle =================
class Circle : public Shape {
private:
    double radius;

public:
    Circle(double r = 0.0) : radius(r) {}

    double getArea() const override { return PI * radius * radius; }
    const char* getName() const override { return "Circle"; }

    double getRadius() const { return radius; }
    void setRadius(double r) { radius = r; }
};

// ================= 派生类 Square（继承 Rectangle） =================
class Square : public Rectangle {
public:
    Square(double side = 0.0) : Rectangle(side, side) {}   // 长=宽=边长

    const char* getName() const override { return "Square"; }

    double getSide() const { return width; }
    void setSide(double s) { width = height = s; }         // 保持长宽相等
};

// ================= 主函数测试 =================
int main() {
    Rectangle rect(3.0, 4.0);
    Circle    cir(2.0);
    Square    sq(5.0);

    // 用基类指针数组实现多态调用
    Shape* shapes[3] = { &rect, &cir, &sq };

    for (int i = 0; i < 3; ++i)
        shapes[i]->show();

    // 额外验证 Square 的接口
    cout << "\nSquare 's side is  " << sq.getSide() << endl;
    sq.setSide(6.0);
    cout << "update the side:  ";
    sq.show();

    return 0;
}