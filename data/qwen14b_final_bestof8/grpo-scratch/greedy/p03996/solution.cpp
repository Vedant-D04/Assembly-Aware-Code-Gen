#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    int Q;
    cin >> Q;
    
    vector<int> operations(Q);
    for(int i = 0; i < Q; ++i) {
        cin >> operations[i];
    }
    
    unordered_map<int, int> countMap;
    for(int op : operations) {
        countMap[op]++;
    }
    
    bool possible = true;
    for(const auto& entry : countMap) {
        if(entry.second % N != 0) {
            possible = false;
            break;
        }
    }
    
    cout << (possible ? "Yes" : "No") << endl;
    
    return 0;
}
