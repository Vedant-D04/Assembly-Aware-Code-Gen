#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<pair<ll, ll>> participants(n);
    for (int i = 0; i < n; ++i) {
        cin >> participants[i].first >> participants[i].second;
    }

    // Sort participants by the sum of their height and power
    sort(participants.begin(), participants.end(), [](const pair<ll, ll>& a, const pair<ll, ll>& b) {
        return a.first + a.second < b.first + b.second;
    });

    ll current_height = 0;
    int result = 0;

    for (const auto& [height, power] : participants) {
        if (current_height <= height) {
            current_height += power;
            ++result;
        }
    }

    cout << result << '\n';

    return 0;
}
