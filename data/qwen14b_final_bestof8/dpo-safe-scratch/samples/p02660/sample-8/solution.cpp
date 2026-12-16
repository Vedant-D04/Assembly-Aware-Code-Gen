#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int main(){
    long long n;
    cin >> n;
    if(n==1){
        cout << 0;
        return 0;
    }
    long long ans = 0;
    for(long long i = 2;i <= sqrt(n);i++){
        if(n%i==0){
            long long count = 0;
            while(n%i==0){
                count++;
                n/=i;
            }
            ans += count;
        }
    }
    if(n!=1)ans++;
    cout << ans;
}
