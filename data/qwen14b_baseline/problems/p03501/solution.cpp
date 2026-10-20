#include <iostream>
using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;
    
    int plan1 = A * N;
    int plan2 = B;
    
    cout << min(plan1, plan2) << endl;
    
    return 0;
}
