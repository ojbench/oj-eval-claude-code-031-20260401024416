#include "src.hpp"
#include<iostream>

using namespace std;

int main() {
    pylist ls;
    ls.append(1);
    ls.append(2);
    ls.append(3);
    cout << "Initial ls = " << ls << endl;

    pylist ls3;
    ls3.append(6);
    cout << "Initial ls3 = " << ls3 << endl;

    ls[0] = ls3;
    cout << "After ls[0] = ls3, ls = " << ls << endl;

    ls3.append(7);
    cout << "After ls3.append(7), ls3 = " << ls3 << endl;
    cout << "Now ls = " << ls << endl;
    cout << "ls[0] = " << ls[0] << endl;
    cout << "ls[0][0] = " << ls[0][0] << " (expected 6)" << endl;
    cout << "ls[0][1] = " << ls[0][1] << " (expected 7)" << endl;
}
