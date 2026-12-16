#include <bits/stdc++.h>
using namespace std;

int main(){
    int N, X;
    cin >> N >> X;
    vector<int> m(N);
    for(auto &x: m) cin >> x;
    
    // Sort the m array
    sort(m.begin(), m.end());
    
    // Calculate the total amount of Moto needed to make at least one of each type
    int total_needed = accumulate(m.begin(), m.end(), 0);
    
    // Subtract this from the total Moto available
    X -= total_needed;
    
    // Now, we want to maximize the number of additional doughnuts we can make
    // We can do this by repeatedly making the doughnut that requires the least Moto
    int additional_doughnuts = 0;
    while(X >= m[0]){
        X -= m[0];
        additional_doughnuts++;
    }
    
    // The total number of doughnuts is the initial N plus the additional doughnuts
    cout << N + additional_doughnuts << endl;
}
