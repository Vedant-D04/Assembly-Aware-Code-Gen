#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N,M,Q;
    cin >> N >> M >> Q;
    vector<int> ops(Q);
    for(auto &op:ops) cin >> op;
    unordered_map<int,int> freq;
    for(auto op:ops) freq[op]++;
    bool possible = true;
    for(auto &[_, cnt]:freq){
        if(cnt % N != 0){
            possible = false;
            break;
        }
    }
    cout << (possible ? "Yes" : "No") << "\n";
}
