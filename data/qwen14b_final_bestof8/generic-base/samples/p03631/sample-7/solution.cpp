#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    int hundreds = N / 100;
    int units = N % 10;
    if (hundreds == units) {
        cout << "Yes";
    } else {
        cout << "No";
    }
    return 0;
}
