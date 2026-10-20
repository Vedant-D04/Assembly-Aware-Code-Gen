#include <iostream>
using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;

    // Maximum number of people subscribing to both newspapers
    int max_both = min(A, B);

    // Minimum number of people subscribing to both newspapers
    int min_both = max(0, A + B - N);

    cout << max_both << " " << min_both << endl;

    return 0;
}
