#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Calculate the overall XOR of all numbers
    int overall_xor = accumulate(a.begin(), a.end(), 0, bit_xor<int>());

    // The number on the scarf of each cat can be found by XORing the overall_xor with the corresponding a_i
    vector<int> result(N);
    for (int i = 0; i < N; ++i) {
        result[i] = overall_xor ^ a[i];
    }

    // Output the result
    for (int i = 0; i < N; ++i) {
        cout << result[i];
        if (i < N - 1) {
            cout << " ";
        }
    }
    cout << endl;

    return 0;
}
