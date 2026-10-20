#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string S;
    cin >> S;
    int N;
    cin >> N;
    
    vector<pair<int, int>> operations(N);
    for (int i = 0; i < N; ++i) {
        cin >> operations[i].first >> operations[i].second;
    }
    
    int len = S.size();
    vector<int> left_shift(len, 0);
    vector<int> right_shift(len, 0);
    
    for (const auto& op : operations) {
        int L = op.first - 1;
        int R = op.second - 1;
        left_shift[L]++;
        if (R + 1 < len) {
            right_shift[R + 1]++;
        }
    }
    
    vector<int> cumulative_left_shift(len, 0);
    vector<int> cumulative_right_shift(len, 0);
    
    cumulative_left_shift[0] = left_shift[0];
    for (int i = 1; i < len; ++i) {
        cumulative_left_shift[i] = cumulative_left_shift[i - 1] + left_shift[i];
    }
    
    cumulative_right_shift[len - 1] = right_shift[len - 1];
    for (int i = len - 2; i >= 0; --i) {
        cumulative_right_shift[i] = cumulative_right_shift[i + 1] + right_shift[i];
    }
    
    bool can_be_palindrome = true;
    for (int i = 0; i < len / 2; ++i) {
        int total_shift = cumulative_left_shift[i] + cumulative_right_shift[len - i - 1];
        char shifted_char = ((S[i] - 'a' + total_shift) % 26) + 'a';
        if (shifted_char != ((S[len - i - 1] - 'a' + total_shift) % 26) + 'a') {
            can_be_palindrome = false;
            break;
        }
    }
    
    if (can_be_palindrome) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    
    return 0;
}
