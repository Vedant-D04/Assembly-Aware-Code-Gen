#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    string S;
    cin >> S;

    vector<int> left(N, 0);
    vector<int> right(N, 0);

    // Count the number of happy people if we consider the left direction
    for (int i = 1; i < N; ++i) {
        if (S[i] == S[i - 1]) {
            left[i] = left[i - 1] + 1;
        } else {
            left[i] = 0;
        }
    }

    // Count the number of happy people if we consider the right direction
    for (int i = N - 2; i >= 0; --i) {
        if (S[i] == S[i + 1]) {
            right[i] = right[i + 1] + 1;
        } else {
            right[i] = 0;
        }
    }

    int max_happy = 0;

    // Try to maximize the number of happy people by performing up to K operations
    for (int i = 0; i < N; ++i) {
        int happy = left[i] + right[i];
        if (i > 0 && S[i] != S[i - 1]) {
            happy++;
        }
        if (i < N - 1 && S[i] != S[i + 1]) {
            happy++;
        }
        max_happy = max(max_happy, happy);
    }

    cout << max_happy << endl;

    return 0;
}
