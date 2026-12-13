# 继承
一句话：**作用：代码复用 + 建立类之间的层次关系，为多态打下基础**

- 父类 / 基类（Base）：被继承的类
- 子类 / 派生类（Derived）：继承出来的类

## 一、基本语法
```cpp
class 子类 : 访问权限 父类 { // 访问权限：public / protected / private
    // 子类自己的成员
};
```
三种继承方式：`public`、`protected`、`private`

### 继承后成员权限变化表
| 基类成员 | public 继承 | protected 继承 | private 继承 |
| --- | --- | --- | --- |
| public | public | protected | private |
| protected | protected | protected | private |
| private | 不可见（基类内部才能访问） | 不可见 | 不可见 |

> 
> 重点：基类 `private` 成员，**无论哪种继承，子类都不能直接访问**，只能通过基类的 public/protected 接口访问。
> 工程最常用：**public 公有继承**（is-a 关系）


## 二、继承的意义

1. **代码复用**：子类不用重复写基类已经有的属性和方法
2. **扩展**：在原有类基础上新增功能
3. **形成层次结构**：支持后续多态

## 三、构造函数与析构函数继承规则
1. **子类不会继承父类的构造函数、析构函数**
2. **创建子类对象**：先调用父类的构造函数，再调用子类的构造函数
3. **销毁子类对象**：先调用子类的析构函数，再调用父类的析构函数、
4. 如果基类没有默认构造函数，子类构造初始化列表必须显式调用基类的有参构造函数

## 四、同名成员（隐藏/重定义）
子类成员和基类成员同名：**子类成员隐藏基类同名成员**（不是重写，重写是虚函数 + 多态）

- 子类直接访问：优先子类自己的
- 想要访问基类同名：`基类名::成员`

```cpp
class Base {
public:
    void func() {
        cout << "Base func" << endl;
    }
};
class Derived : public Base {
public:
    void func() {
        cout << "Derived func" << endl;
    }
};

int main() {
    Derived d;
    d.func();          // 子类版本
    d.Base::func();    // 强制调用基类版本
    return 0;
}
```

## 五、多继承

一个子类同时继承多个基类。
语法：`class A : public B, public C {};`
风险：**菱形继承（钻石继承）带来二义性、数据冗余**

菱形继承示意：

```
        Person
       /      \
    Student  Teacher
       \      /
        Worker
```
两个子类各保留一份 Person 副本，造成冗余和二义性。

解决：**虚继承 virtual**
```cpp
class Student : virtual public Person {};
class Teacher : virtual public Person {};
```
虚继承会让多个派生类共享同一份虚基类成员。

## 七、继承 + 友元、静态成员
- 友元关系不能继承：基类友元不等于子类友元
- 静态成员属于类本身，继承后所有派生类共享这一份静态成员

## 八、面试常问

1. **三种继承方式区别？**
- public： 基类public → 子类public，基类protected → 子类protected，基类private → 子类不可见
- protected: 基类public/protected → 子类protected，外部不可访问，子类内部、子类的子类可以访问
- private: 基类public/protected → 子类private，只能子类内部访问，后代子类不可访问

2. **基类private成员子类能不能访问？**
- 不能直接访问，只能通过基类提供的 public/protected 成员函数间接访问。

3. **构造、析构函数可以被继承吗？**
- 不继承，子类构造会自动（或手动）调用基类构造；析构自动按先子后基的顺序调用。    

4. **同名函数隐藏（重定义）和虚函数重写（override）区别？**
- 隐藏: 只要名字相同就隐藏，和是否虚函数无关，不要求参数一致；静态绑定
- 重写: 必须是虚函数，返回值、函数签名匹配；动态绑定，用于多态

5. **什么是菱形继承？如何解决？**
- 菱形继承：两个子类同时继承一个基类，导致基类成员冗余和二义性
- 解决：虚继承 virtual

6. **虚继承原理简述？**
- 虚继承会生成虚基类表， 派生类保存虚基类指针，指向虚基类成员，保证多个子类共用一份虚基类数据，消除冗余。

7. **什么使用用继承？**
- 满足 is-a 关系才用公有继承，如果只是想复用代码，用组合。组合比继承耦合更低。

8. **继承和组合区别？**
- **继承（public）：is-a —— 是一种**
`金毛 : public 狗` → 金毛**是一种**狗。
目的：统一接口、多态。派生类可以当成基类对象用。
- **组合：has-a —— 有一个**
`车 里面有 发动机` → 车**有一个**发动机。
目的：复用功能，只是持有这个部件，不是它的一种。

9. **子类对象赋值给父类对象（切片）**
- 父类 引用/指针 可以指向子类对象；直接赋值会发生对象切片：只会保留父类部分，子类部分丢失。
```cpp
class Base {
public:
    int a = 1;
};
class Derived : public Base {
public:
    int b = 2
};
int main() {
    Derived d;
    Base b = d; // 对象切片，d 的子类部分丢失
    Base &ref = d; // 引用不会切片，配合虚函数实现多态
    return 0;
}
```