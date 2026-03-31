#include "src.hpp"
#include<iostream>

using namespace std;

int main() {
    puts("First, have some simple operation just like std::vector.");
    pylist ls;
    ls.append(1);
    cout << ls[0] << endl; // 1
    ls.append(2);
    cout << ls[1] << endl; // 2
    ls.pop();
    ls.append(3);
    cout << ls[1] << endl; // 3 (Now, ls == [1, 3])
    puts("After warming up exercise, your assignment operator will be tested.");
    puts("Now we will test whether your assignment operator will pass by reference.");
    pylist ls2 = ls;
    ls.append(4);
    cout << ls2[2] << endl; // 4 (Now, ls == ls2 == [1, 3, 4]) (Because assignment operator pass by reference. We will not mention this afterward.)
    ls.pop();
    ls2.append(5);
    cout << ls[2] << endl; // 5 (Now, ls == ls2 == [1, 3, 5])
    puts("Now we will test whether your pylist enable nesting.");
    pylist ls3;
    ls3.append(6);
    ls[0] = ls3;
    cout << ls2[0][0] << endl;// 6 (Now, ls == ls2 == [[6], 3, 5])
    ls2.append(ls3);
    ls2[3].append(7);
    ls[1] = pylist();
    cout << ls[0][1] << endl; // 7 (Now, ls == ls2 == [[6, 7], [], 5, [6, 7]])
    cout << "Done!" << endl;
}
