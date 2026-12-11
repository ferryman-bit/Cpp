#include <iostream>
using namespace std;

class Engine {
public:
    void run() {
        cout << "发动机运转\n";
    }
};

// ❶ 继承（错误用法示范）
// Car 不是一种 Engine，语义错。继承把 Engine 的接口暴露出来了
class BadCar : public Engine {
};

// ❷ 组合（正确）
// Car 拥有一个 Engine，只是内部使用它，不对外直接暴露 Engine
class GoodCar {
private:
    Engine engine; // has-a：包含一个发动机
public:
    void start() {
        engine.run(); // 内部转发
    }
};

// ❸ 适合继承的例子：is-a + 多态
class Animal {
public:
    virtual void speak() { cout << "动物叫\n"; }
    virtual ~Animal() = default;
};

class Cat : public Animal { // 猫是一种动物 ✔
public:
    void speak() override { cout << "喵喵\n"; }
};

int main() {
    BadCar bc;
    bc.run(); // 坑：直接暴露了 Engine 的 run，Car 不该有这个对外接口

    GoodCar gc;
    gc.start(); // 对外只有 start，内部才调用发动机

    Animal* a = new Cat;
    a->speak(); // 多态，继承真正的价值在这里
    delete a;
    return 0;
}
