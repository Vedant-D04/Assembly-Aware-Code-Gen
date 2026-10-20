#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    long long t;
    cin >> n >> t;

    vector<long long> h(n);
    for (int i = 0; i < n; ++i) {
        cin >> h[i];
    }

    vector<int> result(n);
    for (int i = 0; i < n; ++i) {
        long long total_time = 0;
        int item = 1;
        while (total_time + h[i] * item <= t) {
            total_time += h[i] * item;
            ++item;
        }
        result[i] = item;
    }

    for (int i = 0; i < n; ++i) {
        cout << result[i] << endl;
    }

    return 0;
}
