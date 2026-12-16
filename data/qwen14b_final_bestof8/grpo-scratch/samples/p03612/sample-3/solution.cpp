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

    int operations = 0;
    for (int i = 0; i < N; ++i) {
        if (p[i] == i + 1) {
            // Find the next position where p[j] != j + 1
            int j = i + 1;
            while (j < N && p[j] == j + 1) {
                ++j;
            }
            if (j == N) {
                // No more elements to swap
                break;
            }
            // Swap p[i] with p[j]
            swap(p[i], p[j]);
            ++operations;
        }
    }

    cout << operations << endl;
    return 0;
}
