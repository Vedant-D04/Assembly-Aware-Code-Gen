#include <iostream>
using namespace std;

int main() {
    int A, B, T;
    cin >> A >> B >> T;

    int total_biscuits = 0;
    for (int time = A; time <= T + 0.5; time += A) {
        total_biscuits += B;
    }

    cout << total_biscuits << endl;
    return 0;
}
