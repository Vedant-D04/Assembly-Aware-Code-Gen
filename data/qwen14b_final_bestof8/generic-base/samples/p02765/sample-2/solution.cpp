#include <iostream>
using namespace std;

int main() {
    int N, R;
    cin >> N >> R;
    int innerRating = R + max(0, 100 * (10 - N));
    cout << innerRating;
    return 0;
}
