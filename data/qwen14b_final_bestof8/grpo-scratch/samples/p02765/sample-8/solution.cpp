#include <iostream>
using namespace std;

int main() {
    int N, R;
    cin >> N >> R;

    int innerRating = R;
    if (N < 10) {
        innerRating += 100 * (10 - N);
    }

    cout << innerRating << endl;
    return 0;
}
