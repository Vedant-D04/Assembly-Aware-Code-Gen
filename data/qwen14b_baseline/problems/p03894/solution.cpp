#include <iostream>
#include <vector>
#include <set>

using namespace std;

int main() {
    int N, Q;
    cin >> N >> Q;

    vector<int> positions(N + 1);
    for (int i = 1; i <= N; ++i) {
        positions[i] = i;
    }

    for (int i = 0; i < Q; ++i) {
        int A, B;
        cin >> A >> B;
        swap(positions[A], positions[B]);
    }

    set<int> possible_positions;
    for (int i = 1; i <= N; ++i) {
        possible_positions.insert(positions[i]);
    }

    int result = possible_positions.size();
    if (result > 1) {
        result++;
    }

    cout << result << endl;

    return 0;
}
