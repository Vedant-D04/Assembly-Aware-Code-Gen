#include <iostream>
using namespace std;

int main() {
    int N, R;
    cin >> N >> R;
    int innerRating = R + (N < 10 ? 100 * (10 - N) : 0);
    cout << innerRating << endl;
    return 0;
}
