#include "src.hpp"
#include<iostream>

using namespace std;

int main() {
    pylist ls;
    ls.append(1);
    ls.append(2);
    ls.pop();
    ls.append(3);

    pylist ls2 = ls;
    ls.append(4);
    ls.pop();
    ls2.append(5);

    pylist ls3;
    ls3.append(6);
    ls[0] = ls3;
    cout << "Line 28: ls2[0][0] = " << ls2[0][0] << endl;// 6

    ls2.append(ls3);
    cout << "Line 29 done: ls = " << ls << endl;

    ls2[3].append(7);
    cout << "Line 30 done: ls = " << ls << ", ls3 = " << ls3 << endl;

    ls[1] = pylist();
    cout << "Line 31 done: ls = " << ls << endl;

    cout << "Line 32: ls[0] = " << ls[0] << endl;
    cout << "Line 32: ls[0][1] = " << ls[0][1] << " (expected 7)" << endl; // 7
}
