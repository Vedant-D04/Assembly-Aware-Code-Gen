#include <iostream>
using namespace std;

struct Card {
    char suit, value;
};

void bubbleSort(Card A[], int N) {
    bool flag = true;
    while (flag) {
        flag = false;
        for (int j = N - 1; j > 0; j -= 2) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
                flag = true;
            }
            if (j - 1 > 0 && A[j - 1].value < A[j - 2].value) {
                swap(A[j - 1], A[j - 2]);
                flag = true;
            }
        }
    }
}

void selectionSort(Card A[], int N) {
    for (int i = 0; i < N; ++i) {
        int minj = i;
        for (int j = i + 1; j < N; ++j) {
            if (A[j].value < A[minj].value) {
                minj = j;
            }
        }
        if (minj != i) {
            swap(A[i], A[minj]);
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
                int foundi = -1, foundj = -1;
                for (int k = 0; k < N; ++k) {
                    if (foundi == -1 && out[k].suit == in[i].suit && out[k].value == in[i].value) {
                        foundi = k;
                    }
                    if (foundj == -1 && out[k].suit == in[j].suit && out[k].value == in[j].value) {
                        foundj = k;
                    }
                    if (foundi != -1 && foundj != -1) {
                        break;
                    }
                }
                if (foundi > foundj) {
                    return false;
                }
            }
        }
    }
    return true;
}

int main() {
    int N;
    cin >> N;
    Card card0[36], card1[36], card2[36];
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
