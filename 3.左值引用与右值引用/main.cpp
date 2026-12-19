#include <iostream> 
#include <string>
#include <utility> // std::move / std::forward
using namespace std;

// 左值引用
void testLvalue(string& s){
    cout << "lvalue:" << s << endl;
}
// const 左值引用
void testConstRef(const string& s){
    cout << "const lvalue:" << s << endl;
}
// 右值引用
void testRvalue(string&& s){
    cout << "rvalue:" << s << endl;
}

int main(){
    int a = 10; // 左值
    int& lr = a ; // 左值引用
    const int& cr = 20; // const 引用绑定右值

    cout << "a = " << a << " lr = " << lr << " cr = " << cr << endl;

    string s = "hello";// 左值
    testLvalue(s);// 左值引用  
    testConstRef(s);// const 左值引用
    testConstRef(string("临时字符串"));// const 可接临时

    //右值引用
    string&& rr = string("rvalue"); //右值引用
    testRvalue(std::move(rr));// rr本身是左值，需要move转为右值

    // std::move 后
    string s2 = std::move(s);// s2接管了s的资源，s变为空
    cout << "s = " << s << ", s2 = " << s2 << endl;

    return 0;
}


