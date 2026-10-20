#include <iostream>
using namespace std;

int main() {
    int A, B, C, D;
    cin >> A >> B >> C >> D;

    // Calculate the overlap interval
    int start = max(A, C);
    int end = min(B, D);

    // The duration of overlap
    int overlap = max(0, end - start);

    cout << overlap << endl;

    return 0;
}
