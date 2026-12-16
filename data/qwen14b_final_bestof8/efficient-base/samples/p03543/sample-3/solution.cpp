#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Extract digits
    int d1 = N / 1000;
    int d2 = (N / 100) % 10;
    int d3 = (N / 10) % 10;
    int d4 = N % 10;

    // Check for three or more consecutive same digits
    if (d1 == d2 && d2 == d3 || d2 == d3 && d3 == d4) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }

    return 0;
}
