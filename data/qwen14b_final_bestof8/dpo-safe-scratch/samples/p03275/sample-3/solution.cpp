#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 1e5 + 5;
const int MAXV = 1e9 + 5;

int N;
int a[MAXN];
int BIT[MAXV + 1];

void update(int idx, int val) {
    while (idx <= MAXV) {
        BIT[idx] += val;
        idx += idx & -idx;
    }
}

int query(int idx) {
    int sum = 0;
    while (idx > 0) {
        sum += BIT[idx];
        idx -= idx & -idx;
    }
    return sum;
}

int main() {
    cin >> N;
    for (int i = 1; i <= N; ++i) {
        cin >> a[i];
    }

    vector<int> medians;
    for (int l = 1; l <= N; ++l) {
        fill(BIT, BIT + MAXV + 1, 0);
        int cnt = 0;
        for (int r = l; r <= N; ++r) {
            update(a[r], 1);
            ++cnt;
            if (cnt % 2 == 1) {
                int target = (cnt / 2) + 1;
                int median = 0;
                for (int j = 1; j <= MAXV; ++j) {
                    if (query(j) >= target) {
                        median = j;
                        break;
                    }
                }
                medians.push_back(median);
            }
        }
    }

    sort(medians.begin(), medians.end());
    int median_of_medians = medians[medians.size() / 2];
    cout << median_of_medians << "\n";

    return 0;
}
