#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int L, N;
    cin >> L >> N;

    vector<int> X(N);
    for (int i = 0; i < N; ++i) {
        cin >> X[i];
    }

    // Sort the coordinates of the trees
    sort(X.begin(), X.end());

    long long max_distance = 0;
    int current_position = 0;
    bool all_trees_burned = false;

    while (!all_trees_burned) {
        // Find the next tree to burn
        int next_tree = -1;
        for (int i = 0; i < N && next_tree == -1; ++i) {
            if (X[i] > current_position) {
                next_tree = i;
            }
        }

        if (next_tree == -1) {
            all_trees_burned = true;
            break;
        }

        // Calculate the distance to the next tree
        long long distance = X[next_tree] - current_position;

        // Update the maximum distance
        max_distance = max(max_distance, distance);

        // Move to the next tree
        current_position = X[next_tree];

        // Determine the direction
        if (current_position > X[0]) {
            // Clockwise
            current_position -= L;
        } else {
            // Counter-clockwise
            current_position += L;
        }
    }

    cout << max_distance << endl;

    return 0;
}
