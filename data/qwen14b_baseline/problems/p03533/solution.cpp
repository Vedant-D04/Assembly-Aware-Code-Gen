#include <iostream>
#include <string>
using namespace std;

bool canTransformToAKIHABARA(const string& S) {
    string target = "AKIHABARA";
    int i = 0, j = 0;
    
    while (i < S.size() && j < target.size()) {
        if (S[i] == target[j]) {
            ++i;
            ++j;
        } else if (target[j] == 'A') {
            ++j;
        } else {
            return false;
        }
    }
    
    // Check if we have consumed all characters in target
    while (j < target.size() && target[j] == 'A') {
        ++j;
    }
    
    return j == target.size();
}

int main() {
    string S;
    cin >> S;
    
    if (canTransformToAKIHABARA(S)) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    
    return 0;
}
