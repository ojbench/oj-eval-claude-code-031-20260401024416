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
    cout << ls[0][1] << endl; // 7
}
