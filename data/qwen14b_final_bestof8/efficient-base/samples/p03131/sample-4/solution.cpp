#include <iostream>
#include <algorithm>

using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    long long K, A, B;
    cin >> K >> A >> B;
    
    if(A >= B){
        cout << K + 1;
    }else{
        long long y = min(K / (A - 1), B / A);
        long long x = K - y * (A - 1);
        cout << x + y * B;
    }
    
    return 0;
}
