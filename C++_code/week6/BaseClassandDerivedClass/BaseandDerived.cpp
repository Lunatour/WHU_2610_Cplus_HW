#include <iostream>
#include <windows.h>
using namespace std;

// ================= 基类 =================
class BaseClass {
public:
    BaseClass() {}
    virtual ~BaseClass() {}                     // 虚析构（好习惯）

    // 普通成员函数：静态绑定（编译期决定）
    void fn1() const {
        cout << "BaseClass::fn1()" << endl;
    }

    // 虚函数：动态绑定（运行期决定）
    virtual void fn2() const {
        cout << "BaseClass::fn2()" << endl;
    }
};

// ================= 派生类 =================
class DerivedClass : public BaseClass {
public:
    DerivedClass() {}

    // 与基类同名同参：隐藏（hiding），仍是非虚
    void fn1() const {
        cout << "DerivedClass::fn1()" << endl;
    }

    // 覆盖（override）基类虚函数
    void fn2() const override {
        cout << "DerivedClass::fn2()" << endl;
    }
};

// ================= 主函数 =================
int main() {
    SetConsoleOutputCP(65001);
    DerivedClass d;                 // 派生类对象
    BaseClass*    pb = &d;          // 基类指针，指向派生类对象
    DerivedClass* pd = &d;          // 派生类指针，指向派生类对象

    cout << "=== 1. 用 DerivedClass 对象调用 ===" << endl;
    d.fn1();
    d.fn2();

    cout << "=== 2. 用 BaseClass* 调用 ===" << endl;
    pb->fn1();
    pb->fn2();

    cout << "=== 3. 用 DerivedClass* 调用 ===" << endl;
    pd->fn1();
    pd->fn2();

    return 0;
}