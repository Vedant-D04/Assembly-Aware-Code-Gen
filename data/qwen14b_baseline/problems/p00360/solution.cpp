#include <iostream>
#include <string>
#include <queue>

using namespace std;

string swapLexSmallest(string s, int k) {
    int n = s.size();
    priority_queue<pair<char, int>, vector<pair<char, int>>, greater<>> pq;
    
    // Count the frequency of each character
    int freq[26] = {0};
    for (char c : s) {
        freq[c - 'a']++;
    }
    
    // Initialize the priority queue with the characters and their frequencies
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            pq.push({i + 'a', freq[i]});
        }
    }
    
    string result = "";
    int remaining = k;
    
    for (int i = 0; i < n; ++i) {
        char currentChar = s[i];
        
        // Try to find the smallest character that can be placed at position i
        while (!pq.empty() && pq.top().first < currentChar) {
            char nextChar = pq.top().first;
            int count = pq.top().second;
            pq.pop();
            
            if (count > 0) {
                result += nextChar;
                count--;
                if (count > 0) {
                    pq.push({nextChar, count});
                }
                
                remaining--;
                if (remaining == 0) {
                    break;
                }
            }
        }
        
        if (remaining == 0) {
            break;
        }
        
        // If we couldn't find a smaller character, keep the current one
        result += currentChar;
    }
    
    // Append the remaining characters in the original order
    for (int i = result.size(); i < n; ++i) {
        result += s[i];
    }
    
    return result;
}

int main() {
    string s;
    int k;
    cin >> s >> k;
    
    string result = swapLexSmallest(s, k);
    cout << result << endl;
    
    return 0;
}
