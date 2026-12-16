#include <cstdio>
#include <vector>

const int maxn = 100005;

int main() {
    long long n, m, answer = 0;
    scanf("%lld %lld", &n, &m);
    
    // Initialize the remainder array with zeros
    std::vector<int> remainder_count(m, 0);
    
    long long current_remainder = 0;
    remainder_count[0] = 1; // Base case: empty prefix has a remainder of 0
    
    for(int i = 0; i < n; ++i) {
        long long a_i;
        scanf("%lld", &a_i);
        current_remainder = (current_remainder + a_i) % m;
        
        // If current_remainder is negative, adjust it to be positive
        if(current_remainder < 0) {
            current_remainder += m;
        }
        
        answer += remainder_count[current_remainder];
        remainder_count[current_remainder]++;
    }
    
    printf("%lld\n", answer);
    return 0;
}
