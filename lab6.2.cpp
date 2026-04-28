//lab6.2.cpp
#include "Hex.h"
#include <iostream>

using namespace std;

int main() {
    try {
        Hex b, c;
        cout << "Input b (hex): ";
        cin >> b;
        cout << "Input c (hex): ";
        cin >> c;

        cout << "b = " << b << endl;
        cout << "c = " << c << endl;

        cout << "b + c = " << (b + c) << endl;
        cout << "b - c = " << (b - c) << endl;
        cout << "b * c = " << (b * c) << endl;

        Hex zero("0");
        if (c == zero) {
            cout << "b / c: division by zero" << endl;
            cout << "b % c: modulo by zero" << endl;
        }
        else {
            cout << "b / c = " << (b / c) << endl;
            cout << "b % c = " << (b % c) << endl;
        }

        cout << boolalpha;
        cout << "b == c ? " << (b == c) << endl;
        cout << "b != c ? " << (b != c) << endl;
        cout << "b < c ? " << (b < c) << endl;
        cout << "b <= c ? " << (b <= c) << endl;
        cout << "b > c ? " << (b > c) << endl;
        cout << "b >= c ? " << (b >= c) << endl;

    }
    catch (const bad_alloc&) {
        cerr << "bad_alloc" << endl;
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }
    return 0;
}
