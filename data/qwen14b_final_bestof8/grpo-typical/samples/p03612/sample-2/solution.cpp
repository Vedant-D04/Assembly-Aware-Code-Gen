#include<bits/stdc++.h>
using namespace std;

long long readLI(){
    register char c;
    for(c = getchar(); !(c>='0' && c<='9'); c = getchar());
    register long long a=c-'0';
    for(c = getchar(); c>='0' && c<='9'; c = getchar())
        a = (a<<3)+(a<<1)+c-'0';
    return a;
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n = readLI();
    vector<int> a(n);
    for(int i = 0; i < n; ++i) a[i] = readLI();

    int ans = 0;
    for(int i = 0; i < n; ++i){
        if(a[i] == i + 1){
            if(i == n - 1) swap(a[i], a[i - 1]);
            else swap(a[i], a[i + 1]);
            ans++;
        }
    }

    cout << ans;
    return 0;
}
