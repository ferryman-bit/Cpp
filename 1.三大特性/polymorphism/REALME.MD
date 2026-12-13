# 多态
> 多态：同一个接口，不同对象表现出不同行为。一句话：**一条语句，多种形态**

> C++ 多态分为两类：**静态多态（编译期）、动态多态（运行期）**

## 一、分类
### 1. 静态多态（编译时多态）

编译阶段就确定调用哪个函数。

- 函数重载
- 运算符重载
- 模板（函数模板、类模板）

特点：效率高，无虚函数开销。

### 2. 动态多态（运行时多态）
满足三大条件：
- 有继承关系
- 子类重写（overrride）父类虚函数virtual
- 指针或引用调用虚函数

特点：运行时决定调用哪个函数，运行效率低，但扩展性强。

> 重写（覆盖 override）规则：
> 函数名、参数列表、返回值**完全一致**（协变返回除外：返回基类 / 子类指针引用）；`virtual` 可写在基类，子类可省略（推荐写上 `override` 标识）。

⚠️ 区分：
- 重载：函数名相同，参数列表不同
- 重写（覆盖）：函数名、参数列表、返回值完全一致
- 重定义（隐藏）：子类成员隐藏基类同名成员

## 二、多态实现原理
### 1. 虚函数
1. 含有虚函数的类，会生成一张**虚函数表 vtable**（存虚函数地址，属于类，不是对象）
2. 每个对象里面多一个**虚表指针 vptr**，指向本类的虚函数表，在构造时初始化
3. 运行时：通过vptr 找到 vtable，取出对应函数地址调用，实现动态绑定

内存布局简单结论：
- 基类带虚函数：对象开头存vptr
- 子类继承后，自己重写的虚函数会替换虚表里的对应项；新增虚函数追加到虚表末尾


### 2. 纯虚函数 & 抽象类
> 纯虚函数：`virtual 返回值类型 函数名(参数列表) = 0;`

- 含有纯虚函数的类叫 **抽象类**，不能实例化对象
- 子类必须实现全部虚函数，否则子类依然是抽象类
- 多用于定义接口

```cpp
class Shape {
public:
    virtual void draw() = 0; // 纯虚函数
    virtual ~Shape() = default // 虚析构函数
};
class Circle : public Shape {
public:
    void draw() override {
        cout << "Circle draw" << endl;
    }
}
```

## 三、重点易错点
1. **虚析构函数**：基类指针delete子类对象，析构必须virtual，否则子类析构不执行，资源泄露。
```cpp  
class Base {
public:
    Base(){}
    ~Base() { cout << "~Base()" << endl; } // 非虚析构
};
class Derived : public Base {
public:
    Derived() {}
    ~Derived() { cout << "~Derived()" << endl; }
};
int main() {
    Base* p = new Derived();
    delete p; // 只会调用~Base()，子类析构~Derived()不执行
    return 0;
}
```
2. **构造函数不能是虚函数**：vptr 在构造函数体内才初始化，构造的时候虚表还没准备好。
```cpp
class Shape {
public:
    // virtual Shape() { cout << "Shape()" << endl; } // 编译错误
    Shape() { cout << "Shape()" << endl; }
    virtual void draw() = 0;
    virtual ~Shape() { cout << "~Shape()" << endl; }
};
```
3. **析构函数可以是虚函数**，而且强烈建议基类写虚析构。
```cpp 
class Base{
public:
    Base() {}
    virtual ~Base() { cout << "~Base()" << endl; } // 推荐
}
```
4. **final**：修饰虚函数 -> 禁止子类重写；修饰类 -> 禁止继承。
```cpp
class Base {
public:
    virtual void func() final { //禁止子类重写 func()
        cout << "Base::func()" << endl;
    }
};
//class Derived : public Base {
//public:
//    void func() override { // 编译错误: final虚函数不能重写
//};

class A final {};
//class B : public A {}; // 编译错误: final类不能继承
```
5. **override**：只是编译检查，保证确实重写了虚函数，不是语法强制。
```cpp
class Base {
public:
    virtual void func(int x){
        cout << "Base::func()" << endl;
    }
};
class Derived : public Base {
public:
    // void func(int x) override { // 编译错误，参数列表不一致
    void func(int x) override { // 正确，不是语法强制
        cout << "Derived::func()" << endl;
    }
};
```
6. **静态成员函数不能为虚函数**：没有this，不存在对象虚表指针。
```cpp 
class Base {
public:
    // virtual static void func() { // 编译错误，静态成员函数不能为虚函数
    static void func() { // 静态成员函数
        cout << "Base::func()" << endl;
    }
};
```
7. **内联函数**：只是建议，虚函数依然可以是inline；运行时调用不走内联。
```cpp
class Base {
public:
    virtual inline void func() { // 虚函数可以是inline
        cout << "Base::func()" << endl;
    }
    virtual ~Base() = default;
};

class Derived : public Base {
public:
    void func() override { // 虚函数依然可以是inline
        cout << "Derived::func()" << endl;
    }
};
int main() {
    Base* p = new Derived();
    p->func(); // 运行时调用，不内联
    delete p;
    return 0;
}
```

## 四、面试常问
### Q1:什么是多态？静态多态和动态多态区别？
A：多态是同一接口不同实现。
- 静态多态编译期绑定（重载、模板），速度快；
- 动态多态运行期绑定，依靠虚函数、虚表，灵活，有少量运行开销。

### Q2：动态多态实现原理？虚表、虚指针？
A：带虚函数的类维护虚函数表，保护虚函数地址；每个对象携带虚表指针vptr。
- 基类指针指向子类对象时，运行时通过 vptr 查找虚表，调用对应子类版本函数，实现动态绑定；
- 虚表存于只读数据段，不属于对象。

### Q3：虚表什么时候构建，vptr 什么时候赋值？
A：虚表在编译期生成；对象的 vptr在构造函数执行时赋值：所以构造函数里调用虚函数，不会出发多态，调用的是基类版本。

### Q4：构造函数里调用虚函数会触发多态吗？
A：不会，构造子类对象时，先调用基类构造，此时 vptr 先指向基类虚表；等到基类构造完成，进入子类构造才更新vptr为子类虚表。
- 构造内部调用虚函数是当前类版本，析构同理。

### Q5：纯虚函数、抽象类作用？
A：纯虚函数 = 0，类变成抽象类，不能实例化对象；
- 用来定义统一接口，强制子类实现，多用于定义接口。

### Q6：协变返回是什么？
A：重写虚函数时，返回值是基类指针/引用，子类版本返回子类指针/引用，称为协变返回。合法，属于正确重写。

### Q7：override 和 final 作用？
- `override`：告诉编译器，这个函数是用来重写虚函数的，签名不匹配直接编译报错。
- `final`：类标记 final → 不能继承；虚函数标记 final → 子类不能再重写。

### Q8：虚函数开销？
- 每个对象多一个 vptr 指针（8 字节 64位）；
- 虚表占用少量只读内存；
- 运行时查表间接调用，比普通函数略慢，但性能影响不大。

### Q9：菱形继承 + 虚继承和多态的关系？
A：虚继承解决菱形继承二义性；虚继承也会引入虚基表，和虚函数是两套东西，不能混用。

### Q10：如果基类析构不写virtual，delete 基类指针指向子类对象会怎么样？
A：只调用基类析构，子类析构不执行，导致子类资源泄露。
