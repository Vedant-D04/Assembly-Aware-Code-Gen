#include <iostream>
#include <immintrin.h>
#include <cstdint>

using namespace std;

inline bool isRightTriangle(int a, int b, int c) {
    int a2 = a * a;
    int b2 = b * b;
    int c2 = c * c;
    return (a + b > c && a + c > b && b + c > a) &&
           (a2 + b2 == c2 || a2 + c2 == b2 || b2 + c2 == a2);
}

int main() {
    int N;
    cin >> N;
    int sides[3 * 1000];
    for (int i = 0; i < N; ++i) {
        cin >> sides[3 * i] >> sides[3 * i + 1] >> sides[3 * i + 2];
    }

    for (int i = 0; i < N; i += 2) {
        bool result1 = isRightTriangle(sides[3 * i], sides[3 * i + 1], sides[3 * i + 2]);
        if (result1) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }

        if (i + 1 < N) {
            bool result2 = isRightTriangle(sides[3 * (i + 1)], sides[3 * (i + 1) + 1], sides[3 * (i + 1) + 2]);
            if (result2) {
                cout << "YES\n";
            } else {
                cout << "NO\n";
            }
        }
    }

    return 0;
}
