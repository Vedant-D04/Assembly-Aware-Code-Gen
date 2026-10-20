#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, H;
    cin >> N >> H;

    vector<pair<int, int>> katana(N);
    for (int i = 0; i < N; ++i) {
        cin >> katana[i].first >> katana[i].second;
    }

    // Sort katana by the difference between throw and wield damage
    sort(katana.begin(), katana.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return b.second - b.first > a.second - a.first;
    });

    int attacks = 0;
    long long totalDamage = 0;

    for (int i = 0; i < N; ++i) {
        if (totalDamage >= H) {
            break;
        }
        // Throw the katana with the largest difference
        totalDamage += katana[i].second;
        ++attacks;
    }

    // If total damage is still less than H, use the remaining katana to wield
    while (totalDamage < H) {
        int maxWieldDamage = 0;
        for (int i = 0; i < N; ++i) {
            if (katana[i].first > maxWieldDamage) {
                maxWieldDamage = katana[i].first;
            }
        }
        totalDamage += maxWieldDamage;
        ++attacks;
    }

    cout << attacks << endl;
    return 0;
}
