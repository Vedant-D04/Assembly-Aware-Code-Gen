#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        cin >> p[i];
    }

    // Check if the array can be sorted using the allowed operation
    bool canBeSorted = true;
    for (int i = 1; i < N - 1; ++i) {
        if (p[i - 1] > p[i] && p[i] > p[i + 1]) {
            // Found a descending triplet, check if it can be sorted
            if (p[i - 1] != i + 1 || p[i] != i || p[i + 1] != i - 1) {
                canBeSorted = false;
                break;
            }
        }
    }

    if (canBeSorted) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
