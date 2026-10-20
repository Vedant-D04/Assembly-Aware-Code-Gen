#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    
    int count = 0;
    bool found = false;
    
    for (int i = 0; i < N; ++i) {
        int D1, D2;
        cin >> D1 >> D2;
        
        if (D1 == D2) {
            count++;
            if (count >= 3) {
                found = true;
                break;
            }
        } else {
            count = 0;
        }
    }
    
    if (found) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
