#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

bool isPrime(int m, int n) {
    int sumOfSquares = m * m + n * n;
    if (sumOfSquares <= 1) return false;

    // Check if sumOfSquares has exactly 8 divisors
    int count = 0;
    for (int i = 1; i <= sqrt(sumOfSquares); ++i) {
        if (sumOfSquares % i == 0) {
            if (i * i == sumOfSquares) {
                count += 1;
            } else {
                count += 2;
            }
        }
    }
    return count == 8;
}

int main() {
    int numDatasets;
    cin >> numDatasets;

    vector<pair<int, int>> datasets(numDatasets);
    for (int i = 0; i < numDatasets; ++i) {
        cin >> datasets[i].first >> datasets[i].second;
    }

    for (const auto& [m, n] : datasets) {
        if (isPrime(m, n)) {
            cout << 'P' << endl;
        } else {
            cout << 'C' << endl;
        }
    }

    return 0;
}
