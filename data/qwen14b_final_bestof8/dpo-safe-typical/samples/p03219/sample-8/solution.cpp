#include <iostream>
using namespace std;

int main() {
    int X, Y;
    cin >> X >> Y;
    cout << X + (Y >> 1) << '\n'; // Using bitwise shift for division by 2
}
