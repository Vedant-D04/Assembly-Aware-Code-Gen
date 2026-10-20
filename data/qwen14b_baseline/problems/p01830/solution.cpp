#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<char, int>> files(N);
    for (int i = 0; i < N; ++i) {
        cin >> files[i].first >> files[i].second;
    }
    
    // Sort files by their lengths
    sort(files.begin(), files.end(), [](const pair<char, int>& a, const pair<char, int>& b) {
        return a.second < b.second;
    });
    
    int deletions = 0;
    int currentHeight = 0;
    
    for (int i = 0; i < N; ++i) {
        if (files[i].first == 'y') {
            // If the file should be deleted, check if we need a new deletion operation
            if (currentHeight + files[i].second > 1000) {
                deletions++;
                currentHeight = files[i].second;
            } else {
                currentHeight += files[i].second;
            }
        }
    }
    
    cout << deletions << endl;
    
    return 0;
}
