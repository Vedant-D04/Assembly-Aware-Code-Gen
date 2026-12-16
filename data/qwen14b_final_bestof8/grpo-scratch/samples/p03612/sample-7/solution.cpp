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
        --p[i]; // Convert to 0-based index for easier manipulation
    }

    vector<bool> visited(N, false);
    int total_swaps = 0;

    for (int i = 0; i < N; ++i) {
        if (!visited[i]) {
            int cycle_length = 0;
            int x = i;
            while (!visited[x]) {
                visited[x] = true;
                x = p[x];
                ++cycle_length;
            }
            if (cycle_length > 1) {
                total_swaps += (cycle_length - 1);
            }
        }
    }

    cout << total_swaps << endl;
    return 0;
}
