#include <iostream>
#include <algorithm>

using namespace std;

int main(){
    long long k,a,b;
    cin >> k >> a >> b;
    if(k <= a){
        cout << k+1;
        return 0;
    }
    long long ans = (k-a)/(b-1)*a + (k-a)/(b-1)+1;
    if((k-a)%(b-1)){
        ans += min(a,(k-a)%(b-1));
    }
    cout << ans;
}
