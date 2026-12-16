#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;

const ll MAXN = 1e5 + 5;
ll h, w, n;
ll x[MAXN], y[MAXN];
ll cnt[10];

int main(){
    cin >> h >> w >> n;
    for(int i = 0; i < n; i++){
        cin >> x[i] >> y[i];
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(abs(x[i] - x[j]) <= 1 && abs(y[i] - y[j]) <= 1){
                int c = abs(x[i] - x[j]) + abs(y[i] - y[j]);
                cnt[c]++;
            }
        }
    }
    for(int i = 0; i < 10; i++){
        cout << cnt[i] / 2 << endl;
    }
    return 0;
}
