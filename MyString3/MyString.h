#pragma once
#include <iostream>
using namespace std;

class MyString
{
    char* data;
    int length;
public:
    MyString();
    MyString(const char* str);
    MyString(const MyString& other);
    MyString(MyString&& other);
    MyString& operator=(const MyString& other);
    MyString& operator=(MyString&& other);
    MyString operator*(const MyString& other) const;
    MyString operator/(const MyString& other) const;
    void show() const { cout << this->data << endl; }
    void get_data() { cout << this->data << endl; }
    int size() const;
    void empty() const;
    const char* c_str() const;
    char at(int index) const;
    void push_back(char c);
    void pop_back();
    void clear();
    void append(const char* str);
    void assign(const char* str);
    int find(char c) const;
    MyString substr(int pos, int count) const;
    void resize(int newSize);
    ~MyString();
};