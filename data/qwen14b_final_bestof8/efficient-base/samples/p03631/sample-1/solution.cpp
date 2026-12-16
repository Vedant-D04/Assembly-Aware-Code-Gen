#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    int hundreds = N / 100;
    int units = N % 10;

    if (hundreds == units) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }

    return 0;
}
