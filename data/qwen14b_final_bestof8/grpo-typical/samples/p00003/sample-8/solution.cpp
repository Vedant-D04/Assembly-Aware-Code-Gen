#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    int a, b, c;
    for(int i = 0; i < N; ++i){
        cin >> a >> b >> c;
        int max_side = max({a, b, c});
        int sum_squares = 0;
        if (a == max_side) sum_squares = b*b + c*c;
        else if (b == max_side) sum_squares = a*a + c*c;
        else sum_squares = a*a + b*b;
        
        if (max_side * max_side == sum_squares) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
