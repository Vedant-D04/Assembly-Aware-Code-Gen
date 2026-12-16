#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> v(n);
    vector<int> c(n);
    for(int i=0;i<n;i++){
        cin >> v[i];
    }
    for(int i=0;i<n;i++){
        cin >> c[i];
    }
    int ans = -1e9;
    for(int mask=0;mask<(1<<n);mask++){
        int sum_v = 0;
        int sum_c = 0;
        for(int i=0;i<n;i++){
            if(mask&(1<<i)){
                sum_v += v[i];
                sum_c += c[i];
            }
        }
        ans = max(ans,sum_v-sum_c);
    }
    cout << ans;
}
