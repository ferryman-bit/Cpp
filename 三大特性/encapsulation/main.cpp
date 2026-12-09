#include <iostream>

class Person {
private:
    std::string name;
    int age;

public:
    // 构造函数
    Person(std::string n, int a) : name(n), age(a) {}

    // 公共接口
    std::string getName() const {
        return name;
    }

    int getAge() const {
        return age;
    }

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

    // 封装的好处
    // 1. 隐藏实现细节
    // 2. 提高代码安全性
    // 3. 提高代码可扩展性
    
    return 0;

}