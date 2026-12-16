#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll n, m;
    cin >> n >> m;
    
    vector<ll> a(n+1);
    vector<ll> remainder(n+1);
    unordered_map<ll, ll> number_l;
    ll answer = 0;
    
    for(int i=1; i<=n; i++){
        cin >> a[i];
        remainder[i] = (remainder[i-1] + a[i]) % m;
        answer += number_l[remainder[i]];
        number_l[remainder[i]]++;
    }
    
    answer += number_l[0]; // Pairs starting from index 0
    
    cout << answer << "\n";
    return 0;
}
