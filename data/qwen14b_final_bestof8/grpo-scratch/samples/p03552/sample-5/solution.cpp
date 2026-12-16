#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, Z, W;
    cin >> N >> Z >> W;

    vector<int> deck(N);
    for (int &a : deck) cin >> a;

    // Calculate the maximum score X can achieve
    int max_score = 0;
    for (int i = 0; i < N; ++i) {
        int x_hand = (i % 2 == 0) ? deck[i] : Z;
        int y_hand = (i % 2 == 0) ? W : deck[i];
        max_score = max(max_score, abs(x_hand - y_hand));
    }

    cout << max_score << endl;

    return 0;
}
