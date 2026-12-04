#include <iostream>
#define NOGDI
#include<windows.h>
// 抽象类 Shape：只描述“形状”的公共接口，不给出具体实现
class Shape {
public:
    virtual ~Shape() = default;              // 虚析构函数：保证通过基类指针 delete 时正确析构

    virtual double getArea()  const = 0;     // 纯虚函数 —— 计算面积
    virtual double getPerim() const = 0;     // 纯虚函数 —— 计算周长
};

// 派生类：矩形
class Rectangle : public Shape {
public:
    Rectangle(double width, double height)
        : width_(width), height_(height) {}

    double getArea()  const override { return width_ * height_; }        // 长 × 宽
    double getPerim() const override { return 2 * (width_ + height_); }  // 2 × (长 + 宽)

private:
    double width_;
    double height_;
};

// 派生类：圆
class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}

    double getArea()  const override { return kPi * radius_ * radius_; }  // πr²
    double getPerim() const override { return 2 * kPi * radius_; }        // 2πr

private:
    static constexpr double kPi = 3.14159265358979323846;
    double radius_;
};

int main() {
    SetConsoleOutputCP(65001);
    // 多态：用基类指针数组统一管理不同的具体形状
    //Shape* shapes[] = { new Rectangle(3.0, 4.0), new Circle(1.0) };
    Shape* shapes[2];
    shapes[0] = new Rectangle(3.0, 4.0);
    shapes[1] = new Circle(1.0);
    for (const Shape* s : shapes) {
        std::cout << "面积 = " << s->getArea()
                  << "，周长 = " << s->getPerim() << std::endl;
    }

    for (Shape* s : shapes) delete s;   // 虚析构函数保证正确释放派生类对象
    return 0;
}