#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int A, B, C;
    while (cin >> A >> B >> C) {
        if (A == 0 && B == 0 && C == 0) break;
        
        int n;
        cin >> n;
        
        for (int i = 0; i < n; ++i) {
            double R;
            cin >> R;
            
            // Calculate the diagonal of the parallelepiped
            double diagonal = sqrt(A * A + B * B + C * C);
            
            // Check if the diagonal is less than or equal to 2 * R
            if (diagonal <= 2 * R) {
                cout << "OK" << endl;
            } else {
                cout << "NA" << endl;
            }
        }
    }
    return 0;
}
