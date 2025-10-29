#include "MyString.h"
#include <iostream>
#include <cstring>

MyString::MyString() : data(nullptr), length(0)
{
}

MyString::MyString(const char* str)
{
    this->length = strlen(str);
    this->data = new char[this->length + 1];
    strcpy_s(this->data, this->length + 1, str);
}

MyString::MyString(const MyString& other) : length(other.length)
{
    if (other.data) {
        this->data = new char[this->length + 1];
        strcpy_s(this->data, this->length + 1, other.data);
    }
    else {
        this->data = new char[1];
        this->data[0] = '\0';
        this->length = 0;
    }
}


MyString::MyString(MyString&& other)
    : data(other.data), length(other.length)
{
    other.data = nullptr;
    other.length = 0;
}

MyString& MyString::operator=(const MyString& other)
{
    if (this == &other)
        return *this;

    char* new_data = new char[other.length + 1];
    strcpy_s(new_data, other.length + 1, other.data);

    delete[] data;
    data = new_data;
    length = other.length;
    return *this;
}


MyString& MyString::operator=(MyString&& other)
{
    if (this == &other)
        return *this;

    delete[] data;

    data = other.data;
    length = other.length;

    other.data = nullptr;
    other.length = 0;

    return *this;
}


MyString MyString::operator*(const MyString& other) const
{
    if (this->data == nullptr || other.data == nullptr)
        return MyString("");


    char* temp = new char[this->length + 1];
    int count = 0;

    for (int i = 0; i < this->length; i++) {
        char current_char = this->data[i];

        bool found = false;
        for (int j = 0; j < other.length; j++) {
            if (current_char == other.data[j]) {
                found = true;
                break;
            }
        }


        if (found) {
            temp[count] = current_char;
            count++;
        }
    }

    temp[count] = '\0';
    MyString result(temp);
    delete[] temp;
    return result;
}


MyString MyString::operator/(const MyString& other) const
{
    if (this->data == nullptr)
        return MyString("");


    char* temp = new char[this->length + 1];
    int count = 0;


    for (int i = 0; i < this->length; i++) {
        char current_char = this->data[i];


        bool found = false;
        for (int j = 0; j < other.length; j++) {
            if (current_char == other.data[j]) {
                found = true;
                break;
            }
        }


        if (!found) {
            temp[count] = current_char;
            count++;
        }
    }

    temp[count] = '\0';
    MyString result(temp);
    delete[] temp;
    return result;
}

int MyString::size() const
{
    return this->length;
}

void MyString::empty() const
{
    if (this->data == nullptr) {
        cout << "row empty" << endl;
    }
    else {
        for (int i = 0; i < this->length; i++) {
            cout << data[i];
        }
        cout << endl;
    }
}

const char* MyString::c_str() const
{
    return data;
}

char MyString::at(int index) const
{
    if (index < 0 || index >= length) {
        throw std::out_of_range("Index out of range");
    }
    return this->data[index];
}

void MyString::push_back(char c) {
    char* new_data = new char[this->length + 2];

    for (int i = 0; i < this->length; i++) {
        new_data[i] = this->data[i];
    }

    new_data[this->length] = c;
    new_data[this->length + 1] = '\0';

    delete[] this->data;
    this->data = new_data;
    this->length += 1;
}

void MyString::pop_back() {
    if (this->length == 0 || this->data == nullptr) {
        return;
    }
    this->length -= 1;
    char* new_data = new char[this->length + 1];
    for (int i = 0; i < this->length; i++) {
        new_data[i] = this->data[i];
    }
    new_data[this->length] = '\0';
    delete[] this->data;
    this->data = new_data;
}

void MyString::clear()
{
    delete[] data;
    data = nullptr;
    length = 0;
}

void MyString::append(const char* str)
{
    int SIZE = strlen(str);
    char* new_data = new char[this->length + SIZE + 1];
    for (int i = 0; i < this->length; i++) {
        new_data[i] = this->data[i];
    }
    for (int u = 0; u < SIZE; u++) {
        new_data[this->length + u] = str[u];
    }
    delete[] this->data;
    new_data[this->length + SIZE] = '\0';
    this->length += SIZE;
    this->data = new_data;
}

void MyString::assign(const char* str)
{
    if (str == nullptr) {
        delete[] this->data;
        this->data = new char[1];
        this->data[0] = '\0';
        this->length = 0;
        return;
    }

    int SIZE = strlen(str);
    char* new_data = new char[SIZE + 1];

    for (int i = 0; i < SIZE; i++) {
        new_data[i] = str[i];
    }

    new_data[SIZE] = '\0';

    delete[] this->data;
    this->data = new_data;
    this->length = SIZE;
}

int MyString::find(char c) const
{
    for (int i = 0; i < this->length; ++i) {
        if (this->data[i] == c) {
            return i;
        }
    }
    return -1;
}

MyString MyString::substr(int pos, int count) const
{
    if (pos >= this->length) {
        return MyString("");
    }

    if (pos + count > this->length) {
        count = this->length - pos;
    }

    char* sub = new char[count + 1];

    for (int i = 0; i < count; ++i) {
        sub[i] = this->data[pos + i];
    }
    sub[count] = '\0';

    MyString result(sub);
    delete[] sub;
    return result;
}

void MyString::resize(int newSize)
{
    char* new_data = new char[newSize + 1];

    size_t minSize = (newSize < this->length) ? newSize : this->length;

    for (size_t i = 0; i < minSize; ++i) {
        new_data[i] = this->data[i];
    }

    for (size_t i = minSize; i < newSize; ++i) {
        new_data[i] = '\0';
    }

    new_data[newSize] = '\0';

    delete[] this->data;
    this->data = new_data;
    this->length = newSize;
}

MyString::~MyString()
{
    delete[] data;
}