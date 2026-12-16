#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 100005;
const int MAXA = 1000000005;

int a[MAXN];
int cnt[MAXA];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    vector<int> medians;
    for (int i = 0; i < N; ++i) {
        fill(cnt, cnt + MAXA, 0);
        int mid = (i + N) / 2;
        int left = 0, right = MAXA - 1;
        while (left < right) {
            int mid_val = (left + right) / 2;
            int sum = 0;
            for (int j = i; j < N; ++j) {
                sum += cnt[a[j]] > 0 ? 0 : 1;
                if (a[j] <= mid_val) ++cnt[a[j]];
            }
            if (sum <= mid) {
                right = mid_val;
            } else {
                left = mid_val + 1;
            }
        }
        medians.push_back(left);
    }

    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << '\n';

    return 0;
}
