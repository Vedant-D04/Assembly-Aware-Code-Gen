#include <iostream>
#include <vector>
using namespace std;
typedef long long int lli;
const lli mod = 1e9+7;

int main(){
    int n, t;
    cin >> n >> t;
    vector<int> s(n);
    for(int i = 0; i < n; i++){
        cin >> s[i];
    }

    lli ans = 1;
    for(int i = 0; i < n; i++){
        lli count = 1;
        for(int j = i - 1; j >= 0 && s[i] - s[j] <= t; j--){
            count++;
        }
        ans = (ans * count) % mod;
    }
    cout << ans << '\n';
    return 0;
}
