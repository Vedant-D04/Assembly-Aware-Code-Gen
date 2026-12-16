#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<long long> countOccurrences(const string& S, long long l, long long r) {
    int n = S.size() / 2;
    string half = S.substr(0, n);
    
    // Calculate the number of full repetitions of the pattern in the range [l, r]
    long long startBlock = (l - 1) / (2 * n);
    long long endBlock = r / (2 * n);
    
    // Calculate the number of characters in the partial blocks at the start and end
    long long startPartial = max(0LL, l - startBlock * 2 * n);
    long long endPartial = min(r, endBlock * 2 * n) + 1;
    
    // Count occurrences in the partial blocks
    vector<int> startCount(26, 0);
    vector<int> endCount(26, 0);
    
    for (long long i = startPartial; i < min(startPartial + n, (long long)half.size()); ++i) {
        startCount[half[i] - 'a']++;
    }
    
    for (long long i = max(endPartial - n, 0LL); i < endPartial; ++i) {
        endCount[half[i] - 'a']++;
    }
    
    // Calculate the total number of full blocks
    long long fullBlocks = endBlock - startBlock - (startPartial == 0) - (endPartial == 2 * n);
    
    // Prepare the result
    vector<long long> result(26, 0);
    
    // Add counts from full blocks
    for (int i = 0; i < 26; ++i) {
        result[i] += fullBlocks * 2 * n * startCount[i];
    }
    
    // Add counts from partial blocks
    for (int i = 0; i < 26; ++i) {
        result[i] += startCount[i] * (startPartial < n);
        result[i] += endCount[i] * (endPartial > n);
    }
    
    return result;
}

int main() {
    string S;
    long long l, r;
    cin >> S >> l >> r;
    
    vector<long long> result = countOccurrences(S, l, r);
    
    for (long long count : result) {
        cout << count << " ";
    }
    cout << endl;
    
    return 0;
}
