#include <iostream> 
#include <cstring>
using namespace std;

//浅拷贝会出问题的版本
class ShallowDemo {
public:
    char* buf; 
    //构造函数
    ShallowDemo(const char* str) {
        buf = new char[strlen(str) + 1];
        strcpy(buf, str);
    }
    //编译器默认拷贝构造：浅拷贝，只复制指针地址
    ~ShallowDemo() {
        cout << "~ShallowDemo()" << endl;
        delete[] buf;
    }
};

//深拷贝实现版本
class DeepDemo {
public:
    char* buf;
    //构造函数
    DeepDemo(const char* str) {
        buf = new char[strlen(str) + 1];
        strcpy(buf, str);
    }

    //深拷贝：拷贝构造函数
    DeepDemo(const DeepDemo& other) {
        cout << "DeepCopy constructor called" << endl;
        //为新对象分配新的内存空间
        buf = new char[strlen(other.buf) + 1];
        strcpy(buf, other.buf); //拷贝内容
    }

    //深拷贝：拷贝赋值运算符（考虑自赋值）
    DeepDemo& operator=(const DeepDemo& other) {
        if (this == &other) {
            return *this; // 自赋值，直接返回当前对象
        }
        // 释放自己旧资源
        delete[] buf;
        // 新开内存复制数据
        buf = new char[strlen(other.buf) + 1];
        // 拷贝内容
        strcpy(buf, other.buf);
        return *this; // 返回当前对象的引用
    }
    //析构函数
    ~DeepDemo() {
        cout << "~DeepDemo()" << endl;
        delete[] buf;
    }

    void show() {
        cout << "buf = " << buf << ", addr(buf) = " << (void*)buf<< endl;
    }
};

int main() {
    // ========== 浅拷贝演示（运行大概率崩溃）==========
    ShallowDemo s1("Hello, Shallow Copy!");
    ShallowDemo s2 = s1; // 浅拷贝，复制指针地址
    // s1.buf 和 s2.buf 指向同一块内存，出作用域析构两次，程序未定义行为，有可能造成崩溃
    cout << "s1.buf = " << s1.buf << ", addr(s1.buf) = " << (void*)s1.buf << endl;
    cout << "s2.buf = " << s2.buf << ", addr(s2.buf) = " << (void*)s2.buf << endl;

    // ========== 深拷贝演示 ==========
    DeepDemo d1("Hello, Deep Copy!");
    DeepDemo d2 = d1; // 深拷贝，复制内容
    // d1.buf 和 d2.buf 指向不同的内存，出作用域析构一次，不会造成崩溃
    cout << "d1.buf = "; d1.show();
    cout << "d2.buf = "; d2.show();

    DeepDemo d3("Another Deep Copy!");
    d3 = d1; // 深拷贝赋值，复制内容
    cout << "d3.buf = "; d3.show();


    return 0;
}