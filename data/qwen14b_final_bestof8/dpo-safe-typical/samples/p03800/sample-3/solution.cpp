#include <iostream>
#include <vector>
using namespace std;

const int MAXN = 100000 + 5;
char s[MAXN];
int n, vis[MAXN], t[MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> s;

    for(int si = 0; si < 2; si++)
        for(int ti = 0; ti < 2; ti++){
            vis[0] = si;
            vis[1] = ti;

            for(int i = 0; i < n; i++){
                int ni = (i + 1) % n, nni = (i + 2) % n;
                vis[nni] = vis[i] ^ vis[ni] ^ (s[ni] == 'x');
            }

            if(vis[0] == si && vis[1] == ti){
                for(int i = 0; i < n; i++) cout << "SW"[vis[i]];
                cout << "\n";
                return 0;
            }
        }

    cout << "-1\n";
    return 0;
}
