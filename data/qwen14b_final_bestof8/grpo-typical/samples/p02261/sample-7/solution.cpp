#include <iostream>
#include <algorithm>
using namespace std;

struct Card {
    char suit, value;
};

void bubbleSort(Card A[], int N) {
    bool flag = true;
    Card v;
    while (flag) {
        flag = false;
        for (int j = N - 1; j > 0; --j) {
            if (A[j].value < A[j - 1].value) {
                v = A[j];
                A[j] = A[j - 1];
                A[j - 1] = v;
                flag = true;
            }
        }
    }
}

void selectionSort(Card A[], int N) {
    int minj;
    Card v;
    for (int i = 0; i < N; ++i) {
        minj = i;
        for (int j = i + 1; j < N; ++j) {
            if (A[j].value < A[minj].value) {
                minj = j;
            }
        }
        v = A[i];
        A[i] = A[minj];
        A[minj] = v;
    }
}

void trace(Card A[], int N) {
    for (int i = 0; i < N; ++i) {
        cout << A[i].suit << A[i].value;
        if (i < N - 1) cout << " ";
    }
    cout << endl;
}

bool isStable(Card in[], Card out[], int N) {
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (in[i].value == in[j].value) {
                bool found_i = false, found_j = false;
                for (int a = 0; a < N; ++a) {
                    if (!found_i && out[a].value == in[i].value && out[a].suit == in[i].suit) {
                        found_i = true;
                    }
                    if (!found_j && out[a].value == in[j].value && out[a].suit == in[j].suit) {
                        found_j = true;
                    }
                    if (found_i && found_j) break;
                }
                if (!found_i || !found_j) return false;
            }
        }
    }
    return true;
}

int main() {
    int N;
    Card card0[36], card1[36], card2[36];

    cin >> N;

    for (int i = 0; i < N; ++i) {
        cin >> card1[i].suit >> card1[i].value;
        card2[i] = card1[i];
        card0[i] = card1[i];
    }

    bubbleSort(card1, N);
    trace(card1, N);
    cout << (isStable(card0, card1, N) ? "Stable" : "Not stable") << '\n';

    selectionSort(card2, N);
    trace(card2, N);
    cout << (isStable(card0, card2, N) ? "Stable" : "Not stable") << '\n';

    return 0;
}
