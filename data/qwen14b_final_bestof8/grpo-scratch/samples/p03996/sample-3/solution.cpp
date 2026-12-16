#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    int N, M, Q;
    cin >> N >> M >> Q;
    
    vector<int> operations(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> operations[i];
    }
    
    // Count occurrences of each element in the operations list
    unordered_map<int, int> countMap;
    for (int a : operations) {
        countMap[a]++;
    }
    
    // Check if all elements have counts that are multiples of N
    for (const auto& [element, count] : countMap) {
        if (count % N != 0) {
            cout << "No";
            return 0;
        }
    }
    
    cout << "Yes";
    return 0;
}
