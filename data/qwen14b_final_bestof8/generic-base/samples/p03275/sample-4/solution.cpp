#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> a(N);
    for(int &x : a) cin >> x;

    vector<int> medians;
    for(int l = 0; l < N; ++l) {
        multiset<int> window;
        for(int r = l; r < N; ++r) {
            window.insert(a[r]);
            if(window.size() % 2 == 1) {
                auto it = window.begin();
                advance(it, window.size() / 2);
                medians.push_back(*it);
            }
        }
    }

    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << '\n';

    return 0;
}
