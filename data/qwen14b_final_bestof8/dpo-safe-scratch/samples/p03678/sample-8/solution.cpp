#include <bits/stdc++.h>
using namespace std;

// Function to calculate the frequency of each character in a range
vector<int> countFrequency(string &str, long long l, long long r) {
    vector<int> freq(26, 0);
    for(long long i = l - 1; i < r; ++i) {
        ++freq[str[i] - 'a'];
    }
    return freq;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    string S;
    cin >> S;
    long long l, r;
    cin >> l >> r;
    
    // Calculate half length of the string
    int n = S.size() / 2;
    
    // If the range is within the original string, just count the frequency
    if(r <= n){
        cout << countFrequency(S, l, r);
        return 0;
    }
    
    // Otherwise, we need to consider the repeating pattern
    long long totalLength = n * 2;
    long long repeatCount = (r - l + 1) / totalLength;
    long long remainder = (r - l + 1) % totalLength;
    
    vector<int> result(26, 0);
    
    // Count the frequency for the full cycles
    vector<int> fullCycleFreq = countFrequency(S, 1, totalLength);
    for(int i = 0; i < 26; ++i){
        result[i] += fullCycleFreq[i] * repeatCount;
    }
    
    // Count the frequency for the remaining part
    if(remainder > 0){
        vector<int> remainderFreq = countFrequency(S, 1, remainder);
        for(int i = 0; i < 26; ++i){
            result[i] += remainderFreq[i];
        }
    }
    
    // Adjust the start position if necessary
    if(l > n){
        vector<int> startAdjustFreq = countFrequency(S, 1, l - n);
        for(int i = 0; i < 26; ++i){
            result[i] -= startAdjustFreq[i];
        }
    }
    
    // Print the result
    for(int i = 0; i < 26; ++i){
        cout << result[i] << (i == 25 ? "\n" : " ");
    }
    
    return 0;
}
