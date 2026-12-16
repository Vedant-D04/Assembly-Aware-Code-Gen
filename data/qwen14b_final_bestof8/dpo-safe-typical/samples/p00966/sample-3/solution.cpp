#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, a, b, q;
    cin >> n >> a >> b >> q;

    // Preallocate vectors
    vector<int> x(a), h(b);
    vector<char> c(a);
    vector<int> y(b + 1); // Add an extra space for easier handling

    for(int i = 0; i < a; ++i) {
        cin >> x[i] >> c[i];
    }

    for(int i = 0; i < b; ++i) {
        cin >> y[i] >> h[i];
    }
    y[b] = n + 1; // Set the last element to n + 1 to handle the last substring

    // Function to find the left-most position
    auto find_left_most_pos = [&] (int p) {
        while(true) {
            int i = lower_bound(begin(y), end(y), p) - begin(y);
            if(i == 0 || h[i - 1] == 0) break;
            p -= ((p - y[i - 1]) / (y[i] - y[i - 1])) * (y[i] - y[i - 1]);
        }
        return p;
    };

    map<int, char> ans;
    for(int i = 0; i < a; ++i) {
        ans[find_left_most_pos(x[i])] = c[i];
    }

    while(q--) {
        int z; cin >> z;
        z = find_left_most_pos(z);
        cout << (ans.count(z) ? ans[z] : '?');
    }
    cout << endl;
}
