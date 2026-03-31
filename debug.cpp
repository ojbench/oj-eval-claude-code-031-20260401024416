#include "src.hpp"
#include<iostream>

using namespace std;

int main() {
    pylist ls;
    ls.append(1);
    ls.append(2);
    ls.append(3);

    pylist ls2 = ls;
    ls.append(4);

    cout << "Test 1: ls2[2] = " << ls2[2] << " (expected 4)" << endl;
    cout << "Test 1: ls = " << ls << endl;
    cout << "Test 1: ls2 = " << ls2 << endl;

    pylist ls3;
    ls3.append(6);
    ls[0] = ls3;

    cout << "Test 2: ls2[0] = " << ls2[0] << endl;
    cout << "Test 2: ls2[0][0] = " << ls2[0][0] << " (expected 6)" << endl;
    cout << "Test 2: ls = " << ls << endl;
    cout << "Test 2: ls2 = " << ls2 << endl;

    ls2.append(ls3);
    ls2[3].append(7);

    cout << "Test 3: ls2[3] = " << ls2[3] << endl;
    cout << "Test 3: ls3 = " << ls3 << endl;
    cout << "Test 3: ls = " << ls << endl;
    cout << "Test 3: ls2 = " << ls2 << endl;
}
