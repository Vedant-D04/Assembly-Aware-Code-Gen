#include <iostream>
using namespace std;

int main() {
    int K, A, B;
    cin >> K >> A >> B;

    bool canAchieve = false;
    for (int i = A; i <= B; ++i) {
        if (i % K == 0) {
            canAchieve = true;
            break;
        }
    }

    if (canAchieve) {
        cout << "OK" << endl;
    } else {
        cout << "NG" << endl;
    }

    return 0;
}
