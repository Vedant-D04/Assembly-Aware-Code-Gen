#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;
char ans[MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    memset(ans, '?', sizeof(ans));

    for(int i = 0; i < a; ++i){
        int x;
        char c;
        cin >> x >> c;
        ans[x] = c;
    }

    vector<pair<int, int>> hints(b);
    for(int i = 0; i < b; ++i){
        cin >> hints[i].first >> hints[i].second;
    }

    for(int i = 0; i < b; ++i){
        int y = hints[i].first;
        int h = hints[i].second;
        if(h != 0){
            int len = (i + 1 < b) ? hints[i + 1].first - y : n + 1 - y;
            for(int j = 0; j < len; ++j){
                if(ans[y + j] == '?'){
                    ans[y + j] = ans[h + j];
                } else if(ans[y + j] != ans[h + j]){
                    // This case should not happen as per the problem statement
                    // but just in case...
                    ans[y + j] = '?';
                }
            }
        }
    }

    for(int i = 0; i < q; ++i){
        int z;
        cin >> z;
        cout << ans[z];
    }
    cout << '\n';

    return 0;
}
