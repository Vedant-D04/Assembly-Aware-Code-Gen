#include <iostream>
#include <array>

using namespace std;

const int MAX = 100005;

int main() {
    int n, m, q;
    cin >> n >> m >> q;

    array<int, MAX> aa{};
    for(int i = 0; i < q; ++i){
        cin >> aa[i];
        aa[i]--;
    }

    array<int, MAX> b{};
    array<int, MAX> d{};
    array<int, MAX> e{};
    int c = 0;
    array<array<int, MAX>, MAX> v{};

    for(int i = q - 1; i >= 0; i -= 2){ // Loop unrolling
        int a = aa[i];
        if(b[a] == 0){
            d[a] = c;
            e[c] = a;
            c++;
        }
        if(b[a] < n){
            if(d[a] == 0 || b[a] < b[e[d[a] - 1]]){
                v[b[a]][b[a]] = a;
                b[a]++;
            }
        }
        if(i > 0){
            a = aa[i - 1];
            if(b[a] == 0){
                d[a] = c;
                e[c] = a;
                c++;
            }
            if(b[a] < n){
                if(d[a] == 0 || b[a] < b[e[d[a] - 1]]){
                    v[b[a]][b[a]] = a;
                    b[a]++;
                }
            }
        }
    }

    array<bool, MAX> f{};
    for(int x : v[0]) f[x] = true;
    for(int i = 0; i < m; ++i){
        if(!f[i]) v[0][b[0]++] = i;
    }

    fill(f.begin(), f.end(), false);
    for(int x : v[n - 1]) f[x] = true;
    for(int i = 0; i < m; ++i){
        if(!f[i]) v[n - 1][b[n - 1]++] = i;
    }

    if(v[0] == v[n - 1]) cout << "Yes" << '\n';
    else cout << "No" << '\n';

    return 0;
}
