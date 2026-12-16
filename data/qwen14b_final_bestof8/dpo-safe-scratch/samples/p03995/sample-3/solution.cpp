#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main() {
    int R, C;
    cin >> R >> C;
    int N;
    cin >> N;
    vector<int> a(N);
    vector<pair<int, int>> pos(N);
    unordered_map<int, int> rowsum;
    unordered_map<int, int> colsum;
    bool is_possible = true;

    for(int i = 0; i < N; ++i){
        cin >> pos[i].first >> pos[i].second >> a[i];
        pos[i].first--;
        pos[i].second--;
        if(rowsum.find(pos[i].first) == rowsum.end()){
            rowsum[pos[i].first] = a[i];
        } else {
            if((rowsum[pos[i].first] + a[i]) % 2 != 0){
                is_possible = false;
                break;
            }
            rowsum[pos[i].first] = (rowsum[pos[i].first] + a[i]) / 2;
        }
        if(colsum.find(pos[i].second) == colsum.end()){
            colsum[pos[i].second] = a[i];
        } else {
            if((colsum[pos[i].second] + a[i]) % 2 != 0){
                is_possible = false;
                break;
            }
            colsum[pos[i].second] = (colsum[pos[i].second] + a[i]) / 2;
        }
    }

    if(is_possible){
        for(auto& [r, val] : rowsum){
            for(auto& [c, val2] : colsum){
                if(val + val2 < 0){
                    is_possible = false;
                    break;
                }
            }
            if(!is_possible) break;
        }
    }

    if(is_possible) cout << "Yes";
    else cout << "No";

    return 0;
}
