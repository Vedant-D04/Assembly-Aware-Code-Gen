#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    vector<int> sortedA = A;
    sort(sortedA.begin(), sortedA.end());

    int operations1 = 0;
    for (int i = 0; i < N; ++i) {
        if (A[i] != sortedA[i]) {
            // Try to find a position where we can use Operation 2
            bool found = false;
            for (int j = i + 2; j < N; ++j) {
                if (A[j] == sortedA[i] && A[j - 1] == sortedA[i + 1] && A[j - 2] == sortedA[i + 2]) {
                    // Reverse the order of the three elements
                    reverse(A.begin() + i, A.begin() + i + 3);
                    found = true;
                    break;
                }
            }
            if (!found) {
                // If no suitable Operation 2 is found, use Operation 1
                reverse(A.begin() + i, A.begin() + i + 2);
                ++operations1;
            }
        }
    }

    cout << operations1 << endl;
    return 0;
}
