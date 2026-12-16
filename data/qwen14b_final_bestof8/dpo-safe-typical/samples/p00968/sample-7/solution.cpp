#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
using ll = long long;

#define for_(i, a, b) for(int i = (a);i < (b);++i)
#define rfor_(i, a, b) for(int i = (b)-1;i >= (a);--i)
#define rep(i, n) for_(i, 0, n)
#define rrep(i, n) rfor_(i, 0, n)

#define pb push_back
#define mp make_pair
#define ft first
#define sd second

int n;
string s[1003];

bool comp(const string& a, const string& b) {
    int i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        bool is_num_a = isdigit(a[i]);
        bool is_num_b = isdigit(b[j]);

        if (is_num_a && is_num_b) {
            int num_a = 0, num_b = 0;
            while (i < a.size() && isdigit(a[i])) {
                num_a = num_a * 10 + (a[i] - '0');
                ++i;
            }
            while (j < b.size() && isdigit(b[j])) {
                num_b = num_b * 10 + (b[j] - '0');
                ++j;
            }
            if (num_a != num_b) return num_a > num_b;
        } else if (is_num_a) {
            return true;
        } else if (is_num_b) {
            return false;
        } else {
            if (a[i] != b[j]) return a[i] > b[j];
            ++i;
            ++j;
        }
    }
    return a.size() > b.size();
}

int main(){
    cin.tie(0); cout.tie(0);
    ios_base::sync_with_stdio(false);

    cin >> n;
    for_(i, 0, n+1) cin >> s[i];

    for_(i, 0, n) {
        cout << (comp(s[i+1], s[0]) ? '-' : '+') << '\n';
    }

    return 0;
}
