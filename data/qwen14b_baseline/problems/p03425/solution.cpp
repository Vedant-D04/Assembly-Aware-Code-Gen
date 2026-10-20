#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    unordered_map<char, string> names;
    
    for(int i = 0; i < N; ++i) {
        string S;
        cin >> S;
        char firstChar = S[0];
        if(firstChar == 'M' || firstChar == 'A' || firstChar == 'R' || firstChar == 'C' || firstChar == 'H') {
            if(names.find(firstChar) == names.end()) {
                names[firstChar] = S;
            }
        }
    }
    
    int count = 0;
    vector<char> keys;
    for(auto& pair : names) {
        keys.push_back(pair.first);
    }
    
    int size = keys.size();
    for(int i = 0; i < size - 2; ++i) {
        for(int j = i + 1; j < size - 1; ++j) {
            for(int k = j + 1; k < size; ++k) {
                count++;
            }
        }
    }
    
    cout << count << endl;
    
    return 0;
}
