#include <iostream>
using namespace std;

class Point {
private:
    int x, y;

public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}

    // 前缀自增：++p
    Point& operator++() {
        ++x;
        ++y;
        return *this;
    }

    // 后缀自增：p++
    Point operator++(int) {
        Point old = *this;   // 保存自增前的值
        ++(*this);           // 调用前缀++
        return old;          // 返回旧值
    }

    // 前缀自减：--p
    Point& operator--() {
        --x;
        --y;
        return *this;
    }

    // 后缀自减：p--
    Point operator--(int) {
        Point old = *this;   // 保存自减前的值
        --(*this);           // 调用前缀--
        return old;          // 返回旧值
    }

    void show() const {
        cout << "(" << x << ", " << y << ")" << endl;
    }
};

int main() {
    Point p(1, 2);

    cout << "初始 p: ";
    p.show();

    cout << "++p: ";
    (++p).show();

    cout << "p++: ";
    (p++).show();

    cout << "此时 p: ";
    p.show();

    cout << "--p: ";
    (--p).show();

    cout << "p--: ";
    (p--).show();

    cout << "此时 p: ";
    p.show();

    return 0;
}