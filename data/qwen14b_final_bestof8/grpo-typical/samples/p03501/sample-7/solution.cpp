#include <iostream>
using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;

    int fee_plan1 = N * A;
    if (fee_plan1 <= B) {
        cout << fee_plan1 << '\n';
    } else {
        cout << B << '\n';
    }
}
