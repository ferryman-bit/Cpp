#include <iostream>

class Person {
private:
    // 私有属性：外部无法直接访问
    std::string name;
    int age;

public:
    // 构造函数，用于初始化Person对象的name和age属性
    Person(std::string n, int a) : name(n), age(a) {}

    // 公共接口 
    // getName和getAge函数用于获取私有属性的值
    std::string getName() const {
        return name;
    }

    int getAge() const {
        return age;
    }
    // setName函数用于修改私有属性的值
    void setName(std::string n) {
        name = n;
    }
};

int main() {
    // 封装
    // 1. 将属性和行为作为一个整体，表现对象的特征和行为
    // 2. 将属性和行为封装到类中，外界只能通过公共接口访问，保护类的内部数据不被随意改变
    // 3. 封装是面向对象三大特性之一（封装、继承、多态）

    // 创建一个Person对象
    Person person("Alice", 30);
    // 通过公共接口访问属性
    std::cout << "Name: " << person.getName() << ", Age: " << person.getAge() << std::endl;
    // 尝试直接访问私有属性（编译错误）
    // std::cout << "Name: " << person.name << ", Age: " << person.age << std::endl;

    // 通过公共接口修改属性
    person.setName("Bob");
    std::cout << "Updated Name: " << person.getName() << std::endl;
    
    return 0;
}

/*
进阶小代码：const 成员函数演示
class Student {
private:
    int id = 1001;
public:
    // const 成员函数，不修改成员
    void print() const {
        cout << id << endl;
    }
};

int main() {
    const Student s;
    s.print();
    return 0;
}
*/