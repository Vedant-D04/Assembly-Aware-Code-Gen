#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, M, Q;
    cin >> N >> M >> Q;
    
    vector<int> operations(Q);
    for(int i = 0; i < Q; ++i) {
        cin >> operations[i];
    }
    
    unordered_map<int, int> frequency;
    for(int i = 0; i < Q; ++i) {
        frequency[operations[i]]++;
    }
    
    for(const auto& [num, count] : frequency) {
        if(count % N != 0) {
            cout << "No" << endl;
            return 0;
        }
    }
    
    cout << "Yes" << endl;
    return 0;
}
