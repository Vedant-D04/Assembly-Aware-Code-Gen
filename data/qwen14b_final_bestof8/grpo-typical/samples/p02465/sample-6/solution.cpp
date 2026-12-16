#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int m;
    cin >> m;
    vector<int> b(m);
    for(int i = 0; i < m; ++i) {
        cin >> b[i];
    }

    vector<int> res;
    int i = 0, j = 0;
    while(i < n && j < m) {
        if(a[i] == b[j]) {
            ++i;
            ++j;
        } else if(a[i] < b[j]) {
            res.push_back(a[i]);
            ++i;
        } else {
            ++j;
        }
    }
    while(i < n) {
        res.push_back(a[i]);
        ++i;
    }

    for(int x : res) {
        cout << x << '\n';
    }

    return 0;
}
