#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    long long sumA = 0, sumB = 0;
    for(int i = 0; i < n; ++i){
        cin >> a[i];
        sumA += a[i];
    }
    for(int i = 0; i < n; ++i){
        cin >> b[i];
        sumB += b[i];
    }
    if(sumA < sumB){
        cout << -1 << '\n';
        return 0;
    }
    vector<int> need, excess;
    for(int i = 0; i < n; ++i){
        if(a[i] < b[i]){
            need.emplace_back(b[i] - a[i]);
        }
        else if(a[i] > b[i]){
            excess.emplace_back(a[i] - b[i]);
        }
    }
    sort(excess.begin(), excess.end(), greater<int>());
    sort(need.begin(), need.end());
    int res = need.size();
    int j = 0;
    for(int i = 0; i < need.size() && j < excess.size(); ++i){
        if(need[i] <= excess[j]){
            excess[j] -= need[i];
            if(excess[j] == 0){
                ++j;
            }
            --res;
        }
    }
    cout << res << '\n';
    return 0;
}
