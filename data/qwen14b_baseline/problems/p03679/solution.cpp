#include <iostream>
using namespace std;

int main() {
    long long X, A, B;
    cin >> X >> A >> B;

    long long total_days = A + B;

    if (total_days <= X) {
        cout << "delicious" << endl;
    } else if (total_days <= X + 1) {
        cout << "safe" << endl;
    } else {
        cout << "dangerous" << endl;
    }

    return 0;
}
