#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    long long N, M;
    cin >> N >> M;
    long long Q;
    cin >> Q;
    
    unordered_map<long long, long long> freq;
    for(long long i = 0; i < Q; ++i){
        long long a;
        cin >> a;
        freq[a]++;
    }
    
    bool possible = true;
    for(const auto& [a, count] : freq){
        if(count % N != 0){
            possible = false;
            break;
        }
    }
    
    cout << (possible ? "Yes" : "No") << endl;
    return 0;
}
