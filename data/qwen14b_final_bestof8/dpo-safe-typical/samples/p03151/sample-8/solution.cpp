#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n), b(n);

    long long asum = 0, bsum = 0;
    for(int i = 0; i < n; ++i) {
        cin >> a[i];
        asum += a[i];
    }

    long long needsum = 0;
    for(int i = 0; i < n; ++i) {
        cin >> b[i];
        bsum += b[i];
        if (a[i] < b[i]) {
            needsum += b[i] - a[i];
        }
    }

    if (asum < bsum) {
        cout << "-1\n";
        return 0;
    }

    long long excess = asum - bsum;
    long long ans = 0;

    for(int i = 0; i < n; ++i) {
        if (a[i] > b[i]) {
            if (a[i] - b[i] >= needsum) {
                cout << needsum + ans << "\n";
                return 0;
            } else {
                excess -= (a[i] - b[i]);
                needsum -= (a[i] - b[i]);
                ++ans;
            }
        }
    }

    if (needsum > excess) {
        cout << "-1\n";
    } else {
        cout << ans + needsum << "\n";
    }
    return 0;
}
