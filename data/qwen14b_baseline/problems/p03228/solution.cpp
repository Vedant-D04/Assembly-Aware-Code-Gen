#include <iostream>
using namespace std;

int main() {
    long long A, B, K;
    cin >> A >> B >> K;

    for (int i = 0; i < K; ++i) {
        if (i % 2 == 0) { // Takahashi's turn
            if (A % 2 == 1) --A; // If odd, eat one cookie
            B += A / 2; // Give half to Aoki
            A /= 2; // Keep the other half
        } else { // Aoki's turn
            if (B % 2 == 1) --B; // If odd, eat one cookie
            A += B / 2; // Give half to Takahashi
            B /= 2; // Keep the other half
        }
    }

    cout << A << " " << B << endl;
    return 0;
}
