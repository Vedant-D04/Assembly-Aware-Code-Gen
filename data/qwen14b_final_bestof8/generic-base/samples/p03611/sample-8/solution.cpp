#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> a(N);
    for (int &x : a) cin >> x;

    vector<int> freq(200001, 0);
    for (int x : a) {
        if (x > 0) freq[x - 1]++;
        freq[x]++;
        if (x < 100000) freq[x + 1]++;
    }

    cout << *max_element(freq.begin(), freq.end()) << '\n';
}
