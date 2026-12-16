#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<ll, ll>> participants(n);
    for (int i = 0; i < n; ++i) {
        ll h, p;
        cin >> h >> p;
        participants[i] = {h, p};
    }

    // Sort participants by the sum of their heights and powers
    sort(participants.begin(), participants.end(), [](const pair<ll, ll>& a, const pair<ll, ll>& b) {
        return a.first + a.second < b.first + b.second;
    });

    ll current_height = 0;
    int count = 0;

    for (const auto& [h, p] : participants) {
        if (current_height <= h) {
            current_height += p;
            ++count;
        }
    }

    cout << count << '\n';

    return 0;
}
