#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    vector<int> x(N);
    for(int i = 0; i < N; ++i){
        cin >> x[i];
    }
    
    int L;
    cin >> L;
    
    int Q;
    cin >> Q;
    
    while(Q--){
        int a, b;
        cin >> a >> b;
        --a; --b;
        
        if(a > b){
            swap(a, b);
        }
        
        int days = 0;
        while(a < b){
            int next = upper_bound(x.begin() + a + 1, x.end(), x[a] + L) - x.begin();
            days += 1;
            a = next - 1;
        }
        
        cout << days << "\n";
    }
    
    return 0;
}
