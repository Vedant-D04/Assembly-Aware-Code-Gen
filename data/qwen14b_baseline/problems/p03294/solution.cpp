#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    long long max_f = 0;
    for (long long m = 0; m < 100000; ++m) {
        long long current_f = 0;
        for (int i = 0; i < N; ++i) {
            current_f += m % a[i];
        }
        max_f = max(max_f, current_f);
    }

    cout << max_f << endl;
    return 0;
}
