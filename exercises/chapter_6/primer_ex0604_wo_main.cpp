#include <iostream>
#include "Chapter6.h"

using std::cout; using std::cin; using std::endl;

int fact(int n) {
    int ret = 1; // fact(0)는 1이다.
    while (n > 1) {
        ret *= n--;
    }
    return ret;
}

int fact_alt(int n) {
    int ret = 1;
    for (int val = 1; val <= n; ++val) {
        ret *= val;
    }
    return ret;
}

int fact_interact()
{
    int n = 0, ret = 1;
    cout << "Enter a number: " << endl;
    cin >> n;
    while (n > 1) {
        ret *= n--;
    }
    return ret;
}