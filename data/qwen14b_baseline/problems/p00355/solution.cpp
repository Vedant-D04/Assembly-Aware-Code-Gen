#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    
    int N;
    cin >> N;
    
    bool overlap = false;
    for (int i = 0; i < N; ++i) {
        int s, f;
        cin >> s >> f;
        
        if (a < f && s < b) {
            overlap = true;
            break;
        }
    }
    
    cout << (overlap ? 1 : 0) << endl;
    
    return 0;
}
