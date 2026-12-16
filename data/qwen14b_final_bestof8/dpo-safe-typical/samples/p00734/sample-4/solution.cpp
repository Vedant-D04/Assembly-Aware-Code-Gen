#include <iostream>
using namespace std;
#define MAX 100

int taro[MAX+1];
int hana[MAX+1];

int main(){
    int n, m;
    while(cin >> n >> m && (n || m)){
        int sum1 = 0;
        int sum2 = 0;
        for (int i = 0; i < n; ++i){
            cin >> taro[i];
            sum1 += taro[i];
        }
        for (int i = 0; i < m; ++i){
            cin >> hana[i];
            sum2 += hana[i];
        }

        int diff = sum2 - sum1;
        if(diff & 1){ // If odd difference, cannot balance
            cout << "-1\n";
            continue;
        }
        diff /= 2;
        
        bool found = false;
        int min_sum = 202; // Max possible sum is 2*100=200
        int best_taro = -1;
        int best_hana = -1;

        for (int i = 0; i < n; ++i){
            for (int j = 0; j < m; j += 2){
                int diff1 = taro[i] - hana[j];
                int diff2 = taro[i] - hana[j+1];
                
                if(j+1 < m && diff1 == diff && taro[i] + hana[j+1] < min_sum){
                    min_sum = taro[i] + hana[j+1];
                    best_taro = i;
                    best_hana = j+1;
                    found = true;
                }
                if(diff2 == diff && taro[i] + hana[j] < min_sum){
                    min_sum = taro[i] + hana[j];
                    best_taro = i;
                    best_hana = j;
                    found = true;
                }
            }
        }
        
        if(!found){
            cout << "-1\n";
        } else {
            cout << taro[best_taro] << " " << hana[best_hana] << "\n";
        }
    }
    return 0;
}
