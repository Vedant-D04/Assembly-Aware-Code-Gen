#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

const int MOD = 998244353;

int main() {
    int N, M;
    cin >> N >> M;

    vector<int> nums(2 * N);
    iota(nums.begin(), nums.end(), 0);

    auto is_valid = [&](const vector<int>& perm) {
        for (int i = 0; i < 2 * N; ++i) {
            long long sum_of_squares = static_cast<long long>(i) * i + static_cast<long long>(perm[i]) * perm[i];
            if (sum_of_squares < N * N || sum_of_squares > (2 * N) * (2 * N)) {
                return false;
            }
        }
        return true;
    };

    int count = 0;
    do {
        if (is_valid(nums)) {
            count = (count + 1) % M;
        }
    } while (next_permutation(nums.begin(), nums.end()));

    cout << count << endl;
    return 0;
}
