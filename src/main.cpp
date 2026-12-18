// main class implementation file
// Contains main member functions implementation
#include <iostream>
#include "controller.h"

using namespace std;

int main() {
    try {
        GoFooSystem app;
        app.run();
    } catch (...) {                 // safety net (e.g. out of memory): never crash (C4)
        cout << "Unexpected error. The program will close.\n";
        return 1;
    }
    return 0;
}
