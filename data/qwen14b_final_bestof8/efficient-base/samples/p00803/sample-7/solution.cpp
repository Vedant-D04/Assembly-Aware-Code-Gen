#include <iostream>
#include <cmath>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long max_val = 151200;
    int cubics[54], tetras[96];
    
    // Precompute all cubic numbers up to 53^3 <= 151200
    for(int i = 0; i < 54; ++i){
        cubics[i] = i*i*i;
    }
    
    // Precompute all tetrahedral numbers up to 95*96*97/6 <= 151200
    for(int i = 0; i < 96; ++i){
        tetras[i] = i*(i+1)*(i+2)/6;
    }

    long long num;
    while(cin >> num && num > 0){
        long long best = 0;
        for(int i = 0; i < 54 && cubics[i] <= num; ++i){
            long long remaining = num - cubics[i];
            int j = lower_bound(tetras, tetras + 96, remaining) - tetras;
            if(j < 96 && tetras[j] <= remaining){
                best = max(best, cubics[i] + tetras[j]);
            }
        }
        cout << best << '\n';
    }
}
