#include<iostream>
using namespace std;

// 隐藏：非虚，只要同名就隐藏，参数不一样也隐藏，静态绑定
class BaseHide {
public:
    void func(int) {
        cout << "BaseHide::func(int)\n";
    }
};
class DerivedHide : public BaseHide {
public:
    // 名字一样，参数不同 → 隐藏，不是重写
    void func() {
        cout << "DerivedHide::func()\n";
    }
};

// 虚函数重写 override：要求虚函数、签名匹配，动态绑定
class BaseV {
public:
    virtual void foo(int) {
        cout << "BaseV::foo(int)\n";
    }
};

class DerivedV : public BaseV {
public:
    // 正确重写，加 override 编译器校验
    void foo(int) override {
        cout << "DerivedV::foo(int)\n";
    }
};


int main() {
    // 隐藏：静态绑定，看指针本身类型
    DerivedHide dh;
    dh.func();
    // dh.func(1); // 报错：基类版本被隐藏了

    // 重写：动态绑定，看实际对象类型
    BaseV* p = new DerivedV;
    p->foo(1);
    delete p;

    return 0;
}