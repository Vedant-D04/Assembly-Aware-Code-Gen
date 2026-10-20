#include <iostream>
#include <vector>
#include <map>

using namespace std;

int main() {
    long long N;
    cin >> N;
    
    map<long long, long long> count;
    
    for(long long i = 0; i < N; ++i) {
        long long x, y;
        cin >> x >> y;
        
        // Increment the count for each affected lamp
        count[x]++;
        count[x]--;
        count[x+1]++;
    }
    
    long long X = 0;
    for(auto& [key, value] : count) {
        if(value % 2 != 0) {
            X = key;
            break;
        }
    }
    
    cout << X << endl;
    
    return 0;
}
