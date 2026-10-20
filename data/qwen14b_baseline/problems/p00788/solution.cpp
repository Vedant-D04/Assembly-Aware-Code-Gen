#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

// Function to calculate the greatest common divisor
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to reduce a fraction
pair<int, int> reduce_fraction(int num, int den) {
    int g = gcd(num, den);
    return {num / g, den / g};
}

// Function to find the closest rational numbers to sqrt(p)
void find_closest_rationals(int p, int n) {
    double sqrt_p = sqrt(p);
    pair<int, int> best_lower = {0, 1}, best_upper = {1, 0};

    for (int y = 1; y <= n; ++y) {
        for (int x = 1; x <= n; ++x) {
            if (static_cast<double>(x) / y > sqrt_p) {
                if (static_cast<double>(x) / y < static_cast<double>(best_upper.first) / best_upper.second) {
                    best_upper = {x, y};
                }
            } else {
                if (static_cast<double>(x) / y > static_cast<double>(best_lower.first) / best_lower.second) {
                    best_lower = {x, y};
                }
            }
        }
    }

    // Reduce the fractions
    best_lower = reduce_fraction(best_lower.first, best_lower.second);
    best_upper = reduce_fraction(best_upper.first, best_upper.second);

    cout << best_upper.first << "/" << best_upper.second << " " << best_lower.first << "/" << best_lower.second << endl;
}

int main() {
    int p, n;
    while (cin >> p >> n) {
        if (p == 0 && n == 0) break;
        find_closest_rationals(p, n);
    }
    return 0;
}
