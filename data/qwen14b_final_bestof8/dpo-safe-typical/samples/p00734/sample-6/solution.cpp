#include <iostream>
using namespace std;
#define MAX 100

int taro[MAX+1];
int hana[MAX+1];

int main(){
    int n, m;
    int card1, card2;

    while(cin >> n >> m && (n || m)){
        int sum1 = 0;
        int sum2 = 0;
        bool found = false;
        for (int i = 0; i < n; ++i){
            cin >> taro[i];
            sum1 += taro[i];
        }
        for (int i = 0; i < m; ++i){
            cin >> hana[i];
            sum2 += hana[i];
        }

        int diff = sum2 - sum1;
        if (diff % 2 != 0){
            cout << "-1\n";
            continue;
        }
        diff /= 2;
        
        // Use an unordered_map to store the required differences
        unordered_map<int, int> diffMap;
        for (int i = 0; i < n; ++i){
            diffMap[taro[i] - diff] = i;
        }
        for (int j = 0; j < m; ++j){
            if (diffMap.count(hana[j])){
                card1 = diffMap[hana[j]];
                card2 = j;
                found = true;
                break;
            }
        }
        if (found) cout << taro[card1] << " " << hana[card2] << "\n";
        else cout << "-1\n";
    }
    return 0;
}
