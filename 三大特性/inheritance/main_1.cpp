#include  <iostream>
#include  <string>

//基类
class Base {
public:
    //默认构造函数
    //Base() {
    //    std::cout << "Base 默认构造" << std::endl;
    //}

    // 构造函数
    Base(int a) {
        std::cout << "Base 构造: " << a << std::endl;    
    }
    ~Base() {
        std::cout << "Base 析构" << std::endl;
    }
};

//派生类   
class Derived : public Base {
public:
    
    // 初始化列表显式调用基类构造函数
    Derived(int x, int y) : Base(x) { 
        std::cout << "Derived 构造: " << y << std::endl;    
    }

    // 初始化列表不显式调用基类构造函数
    //Derived(int x, int y) {
    //    std::cout << "Derived 构造: " << y << std::endl;
    //}

    // 派生类析构函数
    ~Derived() {
        std::cout << "Derived 析构" << std::endl;
    }
};

int main() {
    Derived d(10, 20);//创建派生类对象
    //Base b(10);//创建基类对象
    return 0;
}