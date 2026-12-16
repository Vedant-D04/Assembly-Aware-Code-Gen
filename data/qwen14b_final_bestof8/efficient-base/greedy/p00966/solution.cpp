#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<char> fixed(n + 1, '?');
    for(int i = 0; i < a; ++i){
        int pos;
        char c;
        cin >> pos >> c;
        fixed[pos] = c;
    }

    vector<pair<int, int>> duplicates;
    for(int i = 0; i < b; ++i){
        int y, h;
        cin >> y >> h;
        duplicates.emplace_back(y, h);
    }

    for(auto [y, h] : duplicates){
        if(h == 0) continue;
        int len = y - (duplicates.empty() ? 0 : duplicates.back().first);
        for(int i = 0; i < len; ++i){
            if(fixed[y + i] != '?' && fixed[h + i] != '?'){
                if(fixed[y + i] != fixed[h + i]){
                    // This case should not happen according to the problem statement
                    // but we handle it just in case.
                    fixed[y + i] = fixed[h + i] = '?';
                }
            } else {
                if(fixed[y + i] == '?') fixed[y + i] = fixed[h + i];
                if(fixed[h + i] == '?') fixed[h + i] = fixed[y + i];
            }
        }
    }

    string result;
    for(int i = 0; i < q; ++i){
        int pos;
        cin >> pos;
        result += fixed[pos];
    }

    cout << result << '\n';

    return 0;
}
