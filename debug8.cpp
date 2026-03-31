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

    ls2.append(ls3);
    ls2[3].append(7);
    ls[1] = pylist();

    cout << "After ls[1] = pylist(), ls = " << ls << ", ls2 = " << ls2 << endl;

    ls2[2] = ls[1];
    cout << "After ls2[2] = ls[1], ls = " << ls << ", ls2 = " << ls2 << endl;

    ls2[1].append(8);
    cout << "After ls2[1].append(8), ls = " << ls << ", ls2 = " << ls2 << endl;

    cout << "ls[1] = " << ls[1] << endl;
    cout << "ls2[1] = " << ls2[1] << endl;
    cout << "ls2[2] = " << ls2[2] << endl;
    cout << "ls2[2][0] = " << ls2[2][0] << " (expected 8)" << endl;
}
