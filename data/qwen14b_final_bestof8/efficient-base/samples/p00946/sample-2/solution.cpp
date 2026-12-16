#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> sequence(n);
    unordered_map<int, int> position;

    // Initialize the sequence and position map
    for (int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
        position[i + 1] = i;
    }

    while (m--) {
        int element;
        cin >> element;

        // Get the current position of the element
        int pos = position[element];

        // Move the element to the front
        if (pos > 0) {
            // Shift elements before the current position one step to the right
            for (int i = pos; i > 0; --i) {
                sequence[i] = sequence[i - 1];
                position[sequence[i]] = i;
            }
            // Place the element at the front
            sequence[0] = element;
            position[element] = 0;
        }
    }

    // Output the final sequence
    for (int i = 0; i < n; ++i) {
        cout << sequence[i] << '\n';
    }

    return 0;
}
