#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, R;
    cin >> N >> R;

    int innerRating;
    if (N >= 10) {
        innerRating = R;
    } else {
        innerRating = R + 100 * (10 - N);
    }

    cout << innerRating << '\n';
    return 0;
}
