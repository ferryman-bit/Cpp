#include  <iostream>
using namespace std;

/*
动态代码示例
*/

class Base{
public:
    //虚函数
    virtual void show(){
        cout << "Base::show()" << endl;
    }
    //基类析构最好写成虚析构!
    virtual ~Base(){
        cout << "Base::~Base()" << endl;
    }
};

class Derived : public Base{
public:
    void show() override{  // override 显式标记重写
        cout << "Derived::show()" << endl;
    }
    ~Derived() override{
        cout << "Derived::~Derived()" << endl;
    }
};

int main(){
    Base* p =new Derived; //基类指针指向派生类对象
    p->show(); //运行时多态调用，输出 Derived::show()
    delete p; //释放内存，先调用子类析构函数，再调用基类析构函数
    return 0;
}
