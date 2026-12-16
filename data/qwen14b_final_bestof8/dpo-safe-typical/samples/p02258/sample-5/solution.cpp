#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    int* R = new int[n];
    for (int i = 0; i < n; ++i) {
        cin >> R[i];
    }

    int maxv = -2000000000;
    int minimum = R[0];

    for (int i = 1; i < n; ++i) {
        maxv = max(maxv, R[i] - minimum);
        minimum = min(minimum, R[i]);
    }

    cout << maxv << '\n';
    
    delete[] R;
    return 0;
}
