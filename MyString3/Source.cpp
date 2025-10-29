#include "MyString.h"
#include <iostream>

int main() {
    MyString a = "Microsoft";
    MyString b = "Windows";
    MyString c;
    c = a * b;
    cout << "a * b = ";
    c.show();
    c = a / b;
    cout << "a / b = ";
    c.show();
    MyString d = std::move(a);
    cout << "After move: d = ";
    d.show();

    return 0;
}