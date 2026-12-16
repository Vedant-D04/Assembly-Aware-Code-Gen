#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> p(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> p[i];
    }

    int operations = 0;
    for (int i = 1; i <= N; ++i) {
        if (p[i] == i) {
            for (int j = i + 1; j <= N; ++j) {
                if (p[j] != j) {
                    swap(p[i], p[j]);
                    ++operations;
                    break;
                }
            }
        }
    }

    cout << operations << '\n';
    return 0;
}
