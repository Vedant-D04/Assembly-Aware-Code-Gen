#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> p(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> p[i];
    }

    int operations = 0;
    for (int i = 1; i <= N; ++i) {
        if (p[i] == i) {
            // Find the next position where p[j] != j
            int j = i + 1;
            while (j <= N && p[j] == j) {
                ++j;
            }
            if (j > N) {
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
