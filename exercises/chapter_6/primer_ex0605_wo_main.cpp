#include <iostream>
#include "Chapter6.h"

using std::cout; using std::endl;

double absolute_value(double x) {

    if (x >= 0) {
        return x;
    }
    else {
        return -x;
    }
}