#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    long long operations = 0;
    while (true) {
        long long max_element = *std::max_element(a.begin(), a.end());
        if (max_element <= N - 1) {
            break;
        }
        operations++;
        for (int i = 0; i < N; ++i) {
            if (a[i] == max_element) {
                a[i] -= N;
            } else {
                a[i]++;
            }
        }
    }

    cout << operations << endl;
    return 0;
}
