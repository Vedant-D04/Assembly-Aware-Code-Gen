#include <iostream>
using namespace std;

int main() {
    long long N, A, B, C, D;
    cin >> N >> A >> B >> C >> D;

    // Check if the absolute difference between A and B is within the range [C, D]
    if (abs(B - A) >= C && abs(B - A) <= D) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
