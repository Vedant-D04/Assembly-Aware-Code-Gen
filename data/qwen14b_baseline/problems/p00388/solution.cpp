#include <iostream>
using namespace std;

int main() {
    int H, A, B;
    cin >> H >> A >> B;

    int count = 0;
    for (int h = A; h <= B; ++h) {
        if (H % h == 0) {
            ++count;
        }
    }

    cout << count << endl;
    return 0;
}
