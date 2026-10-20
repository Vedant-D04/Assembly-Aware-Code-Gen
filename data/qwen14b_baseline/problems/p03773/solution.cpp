#include <iostream>
using namespace std;

int main() {
    int A, B;
    cin >> A >> B;
    int start_time = (A + B) % 24;
    cout << start_time << endl;
    return 0;
}
