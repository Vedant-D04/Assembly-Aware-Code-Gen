#include <iostream>
#include <vector>

using namespace std;

int main() {
    long long N, Q;
    cin >> N >> Q;
    
    vector<long long> counts(N, 0);
    long long current_length = N;
    
    for(long long i = 0; i < Q; ++i) {
        long long q;
        cin >> q;
        
        long long full_cycles = q / current_length;
        long long remaining_elements = q % current_length;
        
        for(long long j = 0; j < N; ++j) {
            if(j < remaining_elements) {
                counts[j] += full_cycles + 1;
            } else {
                counts[j] += full_cycles;
            }
        }
        
        current_length = q;
    }
    
    for(long long count : counts) {
        cout << count << endl;
    }
    
    return 0;
}
