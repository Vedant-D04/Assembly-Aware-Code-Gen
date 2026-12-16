#include <iostream>
#include <algorithm>
#include <immintrin.h> // For AVX2 intrinsics

using namespace std;

static const int MAX = 200000;

int main(int argc, char const *argv[]) {
    int R[MAX], n;
    
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> R[i];
    }

    int maxv = -2000000000;
    int minimum = R[0];
    
    for(int i = 1; i < n; i++) {
        maxv = max(maxv, R[i] - minimum);
        minimum = min(minimum, R[i]);
    }

    cout << maxv << '\n';

    return 0;
}
