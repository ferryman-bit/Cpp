#include  <iostream>
#include  <string>

//基类
class Person {
protected:
    std::string name;
    int age;
    
public:
    void setInfo(std::string n, int a) {
        name = n;
        age = a;
    }
    void getInfo() {
        std::cout << "Name: " << name << ", Age: " << age << std::endl;
    }
};

//公有继承：Student类继承自Person类，Student类是Person类的子类
class Student : public Person {
private:
    int id;
public:
    void setStu(std::string n, int a, int i) {
        setInfo(n, a); //调用基类的成员函数
        id = i;//设置学生ID
    }
    void showStu() {
        getInfo(); //调用基类的成员函数
        std::cout << "stu ID: " << id << std::endl;
    }
};

int main() {
    Student stu;
    stu.setStu("Tom", 20, 1001);
    stu.showStu();
    
    return 0;
}