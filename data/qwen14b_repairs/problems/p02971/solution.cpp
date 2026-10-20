#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> A(N);
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    // Find the maximum element in the array
    int max_element = *std::max_element(A.begin(), A.end());
    
    // If all elements are the same, the maximum of the rest is the same as the current element
    if (count(A.begin(), A.end(), max_element) == N) {
        for(int i = 0; i < N; ++i) {
            cout << max_element << endl;
        }
        return 0;
    }
    
    // Create a frequency array to count occurrences of each element
    vector<int> freq(200001, 0);
    for(int i = 0; i < N; ++i) {
        freq[A[i]]++;
    }
    
    // Precompute the maximum value excluding the current element
    vector<int> max_excluding(N);
    for(int i = 0; i < N; ++i) {
        if (A[i] == max_element) {
            // If the current element is the maximum, find the next largest element
            int second_max = -1;
            for(int j = 0; j <= 200000; ++j) {
                if (freq[j] > 0 && j != max_element) {
                    second_max = j;
                    break;
                }
            }
            max_excluding[i] = second_max;
        } else {
            // If the current element is not the maximum, the maximum excluding it is the overall maximum
            max_excluding[i] = max_element;
        }
    }
    
    // Output the results
    for(int i = 0; i < N; ++i) {
        cout << max_excluding[i] << endl;
    }
    
    return 0;
}
