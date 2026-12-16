#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, Z, W;
    cin >> N >> Z >> W;

    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // If there's only one card, the score is the absolute difference between Z and that card.
    if (N == 1) {
        cout << abs(Z - a[0]) << endl;
        return 0;
    }

    // Calculate the maximum score X can achieve.
    int max_score = 0;
    for (int i = 0; i < N; ++i) {
        int x_final = a[i];
        int y_final = (i + 1 < N) ? a[i + 1] : W;
        int score = abs(x_final - y_final);
        max_score = max(max_score, score);
    }

    cout << max_score << endl;
    return 0;
}
