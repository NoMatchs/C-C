#include <iostream>

using namespace std;

struct Linked_List
{
    char data;
};

int main()
{
    // int a = 10;
    // cout << "a:" << a << " a's address" << &a << endl;
    // int *p = &a;
    // cout << "p's address" << p << endl;
    // cout << *p << endl;
    // *p = 100;
    // cout << *p << endl;
    // cout << "a:" << a << endl;

    int array[3] = {11, 22, 33};
    int *p = &array[1];

    cout << "p address: " << p << endl;
    cout << "array address: " << array << endl;

    cout << "array address: " << &array[0] << endl;

    cout << "*(p+1): " << *(p + 1) << endl;

    cout << "*p+1: " << *p + 1 << endl;

    return 0;
}