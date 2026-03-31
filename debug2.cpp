#include "src.hpp"
#include<iostream>

using namespace std;

int main() {
    pylist ls;
    ls.append(1);
    ls.append(2);
    ls.append(3);
    cout << "Step 1: ls = " << ls << endl;

    pylist ls2 = ls;
    ls.append(4);
    cout << "Step 2: After ls.append(4), ls2[2] = " << ls2[2] << ", expected 4" << endl;
    cout << "Step 2: ls = " << ls << ", ls2 = " << ls2 << endl;

    ls.pop();
    ls2.append(5);
    cout << "Step 3: After pop and append(5), ls[2] = " << ls[2] << ", expected 5" << endl;
    cout << "Step 3: ls = " << ls << ", ls2 = " << ls2 << endl;

    pylist ls3;
    ls3.append(6);
    ls[0] = ls3;
    cout << "Step 4: After ls[0] = ls3, ls2[0][0] = " << ls2[0][0] << ", expected 6" << endl;
    cout << "Step 4: ls = " << ls << ", ls2 = " << ls2 << ", ls3 = " << ls3 << endl;

    ls2.append(ls3);
    cout << "Step 5: After ls2.append(ls3), ls = " << ls << ", ls2 = " << ls2 << endl;

    ls2[3].append(7);
    cout << "Step 6: After ls2[3].append(7), ls2[3] = " << ls2[3] << ", ls3 = " << ls3 << endl;
    cout << "Step 6: ls = " << ls << ", ls2 = " << ls2 << endl;

    ls[1] = pylist();
    cout << "Step 7: After ls[1] = pylist(), ls = " << ls << ", ls2 = " << ls2 << endl;
    cout << "Step 7: ls[0] = " << ls[0] << endl;
    cout << "Step 7: ls[0][1] = " << ls[0][1] << ", expected 7" << endl;
}
