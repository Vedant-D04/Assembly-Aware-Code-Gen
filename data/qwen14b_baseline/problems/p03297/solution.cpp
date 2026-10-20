#include <iostream>
#include <vector>

using namespace std;

int main() {
    int T;
    cin >> T;
    vector<string> results(T);

    for (int i = 0; i < T; ++i) {
        long long A, B, C, D;
        cin >> A >> B >> C >> D;

        // Check if Snuke can buy juice indefinitely
        if (B <= C) {
            results[i] = "Yes";
        } else if (D >= B - C) {
            results[i] = "Yes";
        } else {
            results[i] = "No";
        }
    }

    for (const auto& result : results) {
        cout << result << endl;
    }

    return 0;
}
