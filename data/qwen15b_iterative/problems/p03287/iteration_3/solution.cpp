#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    unordered_map<long long, int> prefix_sum_count;
    long long prefix_sum = 0;
    prefix_sum_count[0] = 1;

    int count = 0;
    for (int i = 0; i < N; ++i) {
        prefix_sum += A[i];
        if (prefix_sum % M == 0) {
            count += prefix_sum_count[prefix_sum / M];
        }
        prefix_sum_count[prefix_sum]++;
    }

    cout << count << endl;

    return 0;
}
