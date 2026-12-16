#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 2e5 + 5;
const int INF = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, N;
    cin >> H >> W >> N;
    int sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;

    // Convert directions to coordinates changes
    vector<pair<int, int>> dir(26, {0, 0});
    dir['L' - 'A'] = {0, -1};
    dir['R' - 'A'] = {0, 1};
    dir['U' - 'A'] = {-1, 0};
    dir['D' - 'A'] = {1, 0};

    // Check if the piece can be removed by Takahashi
    bool can_remove = false;
    for(int i = 0; i < N; ++i){
        int tr = sr + dir[S[i] - 'A'].first;
        int tc = sc + dir[S[i] - 'A'].second;
        if(tr < 1 || tr > H || tc < 1 || tc > W){
            can_remove = true;
            break;
        }
    }

    if(!can_remove){
        cout << "YES\n";
        return 0;
    }

    // Check if Aoki can prevent removal
    bool can_prevent = false;
    for(int i = 0; i < N; ++i){
        int tr = sr + dir[S[i] - 'A'].first;
        int tc = sc + dir[S[i] - 'A'].second;
        if(tr < 1 || tr > H || tc < 1 || tc > W){
            continue;
        }
        int ar = tr + dir[T[i] - 'A'].first;
        int ac = tc + dir[T[i] - 'A'].second;
        if(ar < 1 || ar > H || ac < 1 || ac > W){
            can_prevent = true;
            break;
        }
    }

    if(can_prevent){
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }

    return 0;
}
