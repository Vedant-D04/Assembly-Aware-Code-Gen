#include <iostream>
#include <algorithm>
using namespace std;

struct Card {
    char suit, value;
};

inline void swapCards(Card& a, Card& b) {
    Card temp = a;
    a = b;
    b = temp;
}

void bubbleSort(Card A[], int N) {
    bool flag = true;
    while (flag) {
        flag = false;
        for (int j = N - 1; j > 0; --j) {
            if (A[j].value < A[j - 1].value) {
                swapCards(A[j], A[j - 1]);
                flag = true;
            }
        }
    }
}

void selectionSort(Card A[], int N) {
    for (int i = 0; i < N; ++i) {
        int minj = i;
        for (int j = i; j < N; ++j) {
            if (A[j].value < A[minj].value) {
                minj = j;
            }
        }
        if (minj != i) {
            swapCards(A[i], A[minj]);
        }
    }
}

void trace(Card A[], int N) {
    cout << A[0].suit << A[0].value;
    for (int i = 1; i < N; ++i) {
        cout << " " << A[i].suit << A[i].value;
    }
    cout << endl;
}

bool isStable(Card in[], Card out[], int N) {
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (in[i].value == in[j].value) {
                int pos_a = -1, pos_b = -1;
                for (int a = 0; a < N; ++a) {
                    if (out[a].suit == in[i].suit && out[a].value == in[i].value) {
                        pos_a = a;
                        break;
                    }
                }
                for (int b = 0; b < N; ++b) {
                    if (out[b].suit == in[j].suit && out[b].value == in[j].value) {
                        pos_b = b;
                        break;
                    }
                }
                if (pos_a > pos_b) {
                    return false;
                }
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
