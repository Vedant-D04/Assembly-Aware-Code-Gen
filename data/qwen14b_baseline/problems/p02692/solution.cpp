#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int N, A, B, C;
    cin >> N >> A >> B >> C;
    
    vector<string> choices(N);
    for (int i = 0; i < N; ++i) {
        cin >> choices[i];
    }
    
    bool possible = true;
    vector<char> result;
    
    for (const auto& choice : choices) {
        if (choice == "AB") {
            if (A > 0 && B > 0) {
                --A;
                ++B;
                result.push_back('B');
            } else if (B > 0 && A > 0) {
                --B;
                ++A;
                result.push_back('A');
            } else {
                possible = false;
                break;
            }
        } else if (choice == "AC") {
            if (A > 0 && C > 0) {
                --A;
                ++C;
                result.push_back('C');
            } else if (C > 0 && A > 0) {
                --C;
                ++A;
                result.push_back('A');
            } else {
                possible = false;
                break;
            }
        } else if (choice == "BC") {
            if (B > 0 && C > 0) {
                --B;
                ++C;
                result.push_back('C');
            } else if (C > 0 && B > 0) {
                --C;
                ++B;
                result.push_back('B');
            } else {
                possible = false;
                break;
            }
        }
    }
    
    if (possible) {
        cout << "Yes" << endl;
        for (char c : result) {
            cout << c << endl;
        }
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
