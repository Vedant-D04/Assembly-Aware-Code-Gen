#include <iostream>
using namespace std;

int main() {
    int n, m, q;
    cin >> n >> m >> q;
    
    int aa[100005];
    for(int i = 0; i < q; ++i) {
        cin >> aa[i];
        --aa[i];
    }

    int b[100005] = {0};
    int d[100005] = {0};
    int e[100005] = {0};
    int c = 0;
    int v[100005][100005];
    int v_size[100005] = {0};

    for(int i = q - 1; i >= 0; --i) {
        int a = aa[i];
        if(b[a] == 0) {
            d[a] = c;
            e[c] = a;
            ++c;
        }
        if(b[a] < n) {
            if(d[a] == 0 || b[a] < b[e[d[a] - 1]]) {
                v[b[a]][v_size[b[a]]++] = a;
                ++b[a];
            }
        }
    }

    bool f[100005] = {0};
    for(int i = 0; i < v_size[0]; ++i) {
        f[v[0][i]] = true;
    }
    for(int i = 0; i < m; ++i) {
        if(!f[i]) {
            v[0][v_size[0]++] = i;
        }
    }

    fill(f, f + m, false);
    for(int i = 0; i < v_size[n - 1]; ++i) {
        f[v[n - 1][i]] = true;
    }
    for(int i = 0; i < m; ++i) {
        if(!f[i]) {
            v[n - 1][v_size[n - 1]++] = i;
        }
    }

    bool result = true;
    for(int i = 0; i < m; ++i) {
        if(v[0][i] != v[n - 1][i]) {
            result = false;
            break;
        }
    }

    cout << (result ? "Yes" : "No") << '\n';

    return 0;
}
