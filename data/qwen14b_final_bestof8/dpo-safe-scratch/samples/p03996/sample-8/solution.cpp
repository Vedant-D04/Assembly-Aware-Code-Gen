#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    int Q;
    cin >> Q;
    
    unordered_map<int, int> countMap;
    vector<int> operations(Q);
    for(int i = 0; i < Q; ++i) {
        cin >> operations[i];
        countMap[operations[i]]++;
    }
    
    bool possible = true;
    for(auto &pair : countMap) {
        if(pair.second % N != 0) {
            possible = false;
            break;
        }
    }
    
    cout << (possible ? "Yes" : "No") << endl;
    
    return 0;
}
