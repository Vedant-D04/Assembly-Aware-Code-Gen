#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    int A, B;
    cin >> A >> B;
    
    vector<int> problems(N);
    for (int i = 0; i < N; ++i) {
        cin >> problems[i];
    }
    
    // Count the number of problems in each category
    int count_A = 0, count_B = 0, count_C = 0;
    for (int score : problems) {
        if (score <= A) {
            count_A++;
        } else if (score >= B + 1) {
            count_C++;
        } else if (score >= A + 1 && score <= B) {
            count_B++;
        }
    }
    
    // Calculate the maximum number of contests
    int max_contests = min(count_A, min(count_B, count_C));
    
    cout << max_contests << endl;
    
    return 0;
}
