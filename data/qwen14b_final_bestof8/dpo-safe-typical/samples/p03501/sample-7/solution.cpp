#include <iostream>
using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;
    
    int plan1 = A * N;
    int min_fee = min(plan1, B);
    
    cout << min_fee << '\n';
}
