#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<char> fixed(n + 1, '?');
    for(int i = 0; i < a; ++i){
        int x;
        char c;
        cin >> x >> c;
        fixed[x] = c;
    }

    vector<pair<int, int>> duplicates;
    for(int i = 0; i < b; ++i){
        int y, h;
        cin >> y >> h;
        duplicates.emplace_back(y, h);
    }

    for(auto [y, h] : duplicates){
        if(h == 0) continue;
        int len = y - duplicates[duplicates.size() - 1].first;
        if(duplicates.size() == 1 || duplicates.back().second == 0){
            len = n + 1 - y;
        }
        for(int j = 0; j < len; ++j){
            if(fixed[y + j] != '?' && fixed[h + j] != '?'){
                assert(fixed[y + j] == fixed[h + j]);
            }
            if(fixed[y + j] == '?'){
                fixed[y + j] = fixed[h + j];
            }
        }
    }

    string result;
    for(int i = 0; i < q; ++i){
        int z;
        cin >> z;
        result += fixed[z];
    }

    cout << result << endl;

    return 0;
}
