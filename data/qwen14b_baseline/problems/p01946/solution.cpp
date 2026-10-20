#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long S, T, D;
    cin >> S >> T >> D;
    vector<long long> w(D);
    for (int i = 0; i < D; ++i) {
        cin >> w[i];
    }

    long long current_weight = S;
    long long days = 0;
    bool ended = false;

    while (current_weight > T) {
        if (days >= D * 100000) { // Arbitrary large number to detect cycles
            cout << -1 << endl;
            return 0;
        }
        current_weight += w[days % D];
        ++days;
    }

    cout << days << endl;
    return 0;
}
