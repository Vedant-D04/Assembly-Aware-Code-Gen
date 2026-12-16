#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<char> fixed(n + 1, '?');
    for(int i = 0; i < a; ++i){
        int x;
        char c;
        cin >> x >> c;
        fixed[x] = c;
    }

    vector<pair<int, int>> duplicates(b);
    for(int i = 0; i < b; ++i){
        cin >> duplicates[i].first >> duplicates[i].second;
    }

    vector<char> result(n + 1, '?');

    for(int i = 0; i < b; ++i){
        int y = duplicates[i].first;
        int h = duplicates[i].second;
        int len = (i + 1 == b) ? n + 1 - y : duplicates[i + 1].first - y;

        for(int j = 0; j < len; ++j){
            if(fixed[y + j] != '?' && fixed[h + j] != '?'){
                if(fixed[y + j] != fixed[h + j]){
                    // This case should never happen as per the problem statement
                    // but included for completeness.
                    result[y + j] = '?';
                    result[h + j] = '?';
                }
            } else if(fixed[y + j] != '?'){
                result[h + j] = fixed[y + j];
                fixed[h + j] = fixed[y + j];
            } else if(fixed[h + j] != '?'){
                result[y + j] = fixed[h + j];
                fixed[y + j] = fixed[h + j];
            }
        }
    }

    for(int i = 0; i < q; ++i){
        int z;
        cin >> z;
        cout << result[z];
    }
    cout << '\n';

    return 0;
}
