#include <iostream>
using namespace std;

int main() {
    string S, T, U;
    int A, B;
    cin >> S >> T >> A >> B >> U;
    
    // Use a ternary operator to minimize branch instructions
    cout << (U == S ? A - 1 : A) << " " << (U == T ? B - 1 : B) << endl;
    
    return 0;
}
