#include <iostream>
#include <vector>
#include <unordered_map>

int main() {
    long long n, m;
    std::cin >> n >> m;

    // Initialize the sequence
    std::vector<long long> sequence(n);
    for(long long i = 0; i < n; ++i){
        sequence[i] = i + 1;
    }

    // Map to store the current position of each element
    std::unordered_map<long long, long long> position;
    for(long long i = 0; i < n; ++i){
        position[sequence[i]] = i;
    }

    // Process each request
    for(long long i = 0; i < m; ++i){
        long long e;
        std::cin >> e;

        if(position.count(e) > 0){
            // Find the current index of the element
            long long currentIndex = position[e];

            // Move the element to the front
            for(long long j = currentIndex; j > 0; --j){
                sequence[j] = sequence[j - 1];
                position[sequence[j]] = j;
            }
            sequence[0] = e;
            position[e] = 0;
        }
    }

    // Output the final sequence
    for(long long i = 0; i < n; ++i){
        std::cout << sequence[i] << "\n";
    }

    return 0;
}
