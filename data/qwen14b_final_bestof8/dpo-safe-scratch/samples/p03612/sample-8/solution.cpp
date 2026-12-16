#include <iostream>
#include <vector>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> p(n);
    for(int &x : p) cin >> x;
    
    int ans = 0;
    for(int i = 0; i < n; ++i){
        if(p[i] == i+1){
            // Find the next element that is not in its correct position
            int j = i+1;
            while(j < n && p[j] == j+1) ++j;
            // Swap p[i] with p[j]
            if(j < n){
                swap(p[i], p[j]);
                ++ans;
            }
        }
    }
    cout << ans << endl;
}
