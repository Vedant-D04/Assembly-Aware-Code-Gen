#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    int Q;
    cin >> Q;

    unordered_map<int, int> freq;
    for (int i = 0; i < Q; ++i) {
        int a;
        cin >> a;
        freq[a]++;
    }

    bool possible = true;
    for (const auto& [a, count] : freq) {
        if (count % N != 0) {
            possible = false;
            break;
        }
    }

    cout << (possible ? "Yes" : "No") << '\n';

    return 0;
}
