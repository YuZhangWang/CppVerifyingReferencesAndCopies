/*
 * @author: YuZhangWang
 * @date: 2022-06-18 11:41:20
 * @link: https://yuzhang.wang/
 */

#include <iostream>
#include <cstring>

using namespace std;

class MyString
{
public:
    MyString();

    MyString(const char* Str);

    MyString(const MyString& Right);

    MyString& operator=(const MyString& Right);

    ~MyString();

    void ShowString();

    friend int Compare(MyString& Left, MyString& Right);

    friend MyString& MaxSizeString(MyString& Left, MyString& Right);

private:
    char* Data;
    int Size;
};

MyString::MyString()
{
    cout << "调用缺省构造函数" << endl;
    Size = 0;

    Data = new char[1];
    if (NULL == Data)
    {
        exit(1);
    }
    *Data = '\0';
}

MyString::MyString(const char* Str)
{
    cout << "调用带参构造函数" << endl;
    if (NULL == Str)
    {
        Size = 0;
        Data = new char[1];
        if (NULL == Data)
        {
            exit(1);
        }
        *Data = '\0';
    }
    else
    {
        Size = strlen(Str);
        Data = new char[Size + 1];
        if (NULL == Data)
        {
            exit(1);
        }
        strcpy(Data, Str);
    }
}

MyString::MyString(const MyString& Str)
{
    cout << "调用拷贝构造函数" << endl;
    Size = Str.Size;
    Data = new char[Size + 1];
    if (NULL == Data)
    {
        exit(1);
    }
    strcpy(Data, Str.Data);
}

MyString& MyString::operator=(const MyString& Str)
{
    cout << "调用赋值运算符函数" << endl;
    if (this == &Str)
    {
        return *this;
    }

    delete[] Data;

    Size = Str.Size;
    Data = new char[Size + 1];
    if (NULL == Data)
    {
        exit(1);
    }

    strcpy(Data, Str.Data);

    return *this;
}

MyString::~MyString()
{
    cout << "调用析构函数" << endl;
    delete[] Data;
}

void MyString::ShowString()
{
    cout << Data << endl;
}

int Compare(MyString& Left, MyString& Right)
{
    int Cmp;
    Cmp = strcmp(Left.Data, Right.Data);
    if (Cmp > 0)
    {
        return 1;
    }
    else if (Cmp == 0)
    {
        return 0;
    }
    else
    {
        return -1;
    }
}

MyString& MaxSizeString(MyString& Left, MyString& Right)
{
    if (Left.Size >= Right.Size)
    {
        return Left;
    }
    else
    {
        return Right;
    }
}

int main()
{
    MyString Str1;
    MyString Str2("C++");
    MyString Str3(Str2);
    Str1 = Str3;
    Str1.ShowString();
    Str2.ShowString();
    Str3.ShowString();

    MyString A("abcd"), B("ABC"), C;
    int Ret = Compare(A, B);
    cout << Ret << endl;
    int Ret1 = 0;
    C = MaxSizeString(A, B);
    C.ShowString();
    return 0;
}