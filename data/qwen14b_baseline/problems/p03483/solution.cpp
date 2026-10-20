#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string S;
    cin >> S;
    int n = S.size();
    
    // Check if it's possible to rearrange S into a palindrome
    vector<int> freq(26, 0);
    for (char c : S) {
        freq[c - 'a']++;
    }
    
    int odd_count = 0;
    for (int count : freq) {
        if (count % 2 != 0) {
            odd_count++;
        }
    }
    
    if (odd_count > 1) {
        cout << -1 << endl;
        return 0;
    }
    
    // Calculate the minimum number of adjacent swaps needed
    int swaps = 0;
    for (int i = 0, j = n - 1; i < j;) {
        if (S[i] == S[j]) {
            i++;
            j--;
        } else {
            int k = j;
            while (k > i && S[k] != S[i]) {
                k--;
            }
            if (k == i) {
                // Swap S[i] with S[i+1]
                swap(S[i], S[i + 1]);
                swaps++;
            } else {
                // Swap S[k] with S[k+1] until it reaches position j
                while (k < j) {
                    swap(S[k], S[k + 1]);
                    swaps++;
                    k++;
                }
                i++;
                j--;
            }
        }
    }
    
    cout << swaps << endl;
    return 0;
}
