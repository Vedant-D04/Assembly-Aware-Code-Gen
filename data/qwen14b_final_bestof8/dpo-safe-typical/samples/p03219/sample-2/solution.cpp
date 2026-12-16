#include <iostream>
using namespace std;
int X, Y;
int main() {
    cin >> X >> Y;
    cout << X + (Y & -2) / 2 << '\n';
}
