#include "src.hpp"
#include<iostream>

using namespace std;

int main() {
    pylist ls;
    ls.append(1);
    ls.append(2);
    ls.pop();
    ls.append(3);
    cout << "After initial setup, ls = " << ls << endl;  // [1, 3]

    pylist ls2 = ls;
    ls.append(4);
    ls.pop();
    ls2.append(5);
    cout << "After append/pop, ls = " << ls << ", ls2 = " << ls2 << endl;  // both should be [1, 3, 5]

    pylist ls3;
    ls3.append(6);
    ls[0] = ls3;
    cout << "After ls[0] = ls3, ls = " << ls << ", ls2 = " << ls2 << ", ls3 = " << ls3 << endl;  // ls == ls2 == [[6], 3, 5]

    ls2.append(ls3);
    cout << "After ls2.append(ls3), ls = " << ls << ", ls2 = " << ls2 << ", ls3 = " << ls3 << endl;  // ls == ls2 == [[6], 3, 5, [6]]

    ls2[3].append(7);
    cout << "After ls2[3].append(7), ls = " << ls << ", ls2 = " << ls2 << ", ls3 = " << ls3 << endl;  // ls == ls2 == [[6, 7], 3, 5, [6, 7]], ls3 = [6, 7]

    ls[1] = pylist();
    cout << "After ls[1] = pylist(), ls = " << ls << ", ls2 = " << ls2 << endl;  // ls == ls2 == [[6, 7], [], 5, [6, 7]]

    cout << "ls[0] = " << ls[0] << endl;  // [6, 7]
    cout << "ls[0][1] = " << ls[0][1] << " (expected 7)" << endl;
}
