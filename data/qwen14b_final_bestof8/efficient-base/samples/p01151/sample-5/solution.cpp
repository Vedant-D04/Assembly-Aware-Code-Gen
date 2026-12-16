#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

bool backtrack(int idx, int sum, vector<int>& cards, vector<int>& result) {
    if (idx == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] != 0 && (sum % cards[i] == 0 || sum == 0)) {
            result[idx] = cards[i];
            int temp = cards[i];
            cards[i] = 0;
            if (backtrack(idx + 1, sum + temp, cards, result)) {
                return true;
            }
            cards[i] = temp;
        }
    }
    return false;
}

int main() {
    int N;
    while (scanf("%d", &N) == 1 && N != 0) {
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            scanf("%d", &cards[i]);
        }
        vector<int> result(N);
        if (backtrack(0, 0, cards, result)) {
            for (int i = 0; i < N; ++i) {
                printf("%d%c", result[i], " \n"[i == N - 1]);
            }
        } else {
            printf("No\n");
        }
    }
    return 0;
}
