#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<char> pos(n + 1, '?');
    for(int i = 0; i < a; ++i){
        int x;
        char c;
        cin >> x >> c;
        pos[x] = c;
    }

    vector<pair<int, int>> subs;
    for(int i = 0; i < b; ++i){
        int y, h;
        cin >> y >> h;
        subs.emplace_back(y, h);
    }

    for(auto& [y, h] : subs){
        if(h == 0) continue;
        for(int k = 0; y + k <= n && h + k <= n; ++k){
            if(pos[y + k] == '?') pos[y + k] = pos[h + k];
            else if(pos[y + k] != pos[h + k]) pos[y + k] = '?';
        }
    }

    string result;
    for(int i = 0; i < q; ++i){
        int z;
        cin >> z;
        result += pos[z];
    }

    cout << result << "\n";
}
