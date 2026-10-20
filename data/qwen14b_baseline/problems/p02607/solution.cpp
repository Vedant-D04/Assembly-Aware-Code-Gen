#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    int count = 0;
    for(int i = 0; i < N; ++i) {
        int ai;
        cin >> ai;
        if((i + 1) % 2 != 0 && ai % 2 != 0) {
            ++count;
        }
    }
    cout << count << endl;
    return 0;
}
