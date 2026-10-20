#include <iostream>
#include <vector>
#include <string>

using namespace std;

string f(int A, int B) {
    string result;
    int total = A + B;
    int maxRun = min(A, B);
    int runLength = 1;
    
    while (result.size() < total) {
        if (runLength <= maxRun) {
            if (A > B) {
                result += 'A';
                --A;
            } else {
                result += 'B';
                --B;
            }
        } else {
            if (A > B) {
                result += 'B';
                --B;
            } else {
                result += 'A';
                --A;
            }
        }
        
        if (A == 0 || B == 0) {
            runLength = 1;
        } else if (result.back() != result[result.size() - 2]) {
            runLength = 1;
        } else {
            ++runLength;
        }
    }
    
    return result;
}

int main() {
    int Q;
    cin >> Q;
    
    vector<string> answers(Q);
    
    for (int i = 0; i < Q; ++i) {
        int A, B, C, D;
        cin >> A >> B >> C >> D;
        string s = f(A, B);
        answers[i] = s.substr(C - 1, D - C + 1);
    }
    
    for (const string& ans : answers) {
        cout << ans << endl;
    }
    
    return 0;
}
