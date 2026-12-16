#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> sequence(n);
    for(int i = 0; i < n; ++i) {
        sequence[i] = i + 1;
    }

    for(int i = 0; i < m; ++i) {
        int e;
        cin >> e;
        for(int j = 0; j < n; ++j) {
            if(sequence[j] == e) {
                sequence.erase(sequence.begin() + j);
                sequence.insert(sequence.begin(), e);
                break;
            }
        }
    }

    for(const auto& num : sequence) {
        cout << num << '\n';
    }

    return 0;
}
