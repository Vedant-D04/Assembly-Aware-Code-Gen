#include <iostream>
using namespace std;

int main() {
    long long n, k;
    cin >> n >> k;

    // The sum of a 3x3 subgrid starting at (i, j) can be calculated as follows:
    // Sum = (7i + j - 7) + (7i + j) + (7i + j + 1) + 
    //       (7(i+1) + j - 7) + (7(i+1) + j) + (7(i+1) + j + 1) + 
    //       (7(i+2) + j - 7) + (7(i+2) + j) + (7(i+2) + j + 1)
    // Simplifying, we get:
    // Sum = 63i + 27j - 27
    // We need this sum modulo 11 to be equal to k
    // So, (63i + 27j - 27) % 11 == k
    // Simplifying further, we get:
    // (4i + 5j - 5) % 11 == k
    // This can be rewritten as:
    // 4i + 5j ≡ k + 5 (mod 11)

    int count = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 5; ++j) { // j can go up to 4 because we need a 3x3 grid
            if ((4 * i + 5 * j) % 11 == (k + 5) % 11) {
                count++;
            }
        }
    }

    cout << count << endl;
    return 0;
}
