#include <iostream>
#include <cmath>
using namespace std;

// Function to find the largest cubic number <= x
int largestCubic(int x) {
    int n = cbrt(x);
    return n * n * n;
}

// Function to find the largest tetrahedral number <= x
int largestTetrahedral(int x) {
    int n = cbrt(6 * x);
    int tetra = n * (n + 1) * (n + 2) / 6;
    return tetra <= x ? tetra : (n - 1) * n * (n + 1) / 6;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int input;
    while (cin >> input && input != 0) {
        int cubic = largestCubic(input);
        int result = cubic;
        int remaining = input - cubic;
        int tetra = largestTetrahedral(remaining);
        result += tetra;
        cout << result << '\n';
    }

    return 0;
}
