#include <iostream>
#include <algorithm>
#include <stdio.h>
using namespace std;

struct Card
{
    char suit, value;
};

bool cmp(const Card &a, const Card &b) {
    return a.value < b.value;
}

void bubbleSort(Card A[], int N) {
    for (int i = 0; i < N; i++) {
        for (int j = N - 1; j > i; j--) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
            }
        }
    }
}

void selectionSort(Card A[], int N) {
    for (int i = 0; i < N; i++) {
        int minj = i;
        for (int j = i + 1; j < N; j++) {
            if (A[j].value < A[minj].value) {
                minj = j;
            }
        }
        if (minj != i) {
            swap(A[i], A[minj]);
        }
    }
}

bool isStable(Card in[], Card out[], int N) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            for (int a = 0; a < N; a++) {
                for (int b = a + 1; b < N; b++) {
                    if (in[i].value == in[j].value && in[i].suit == out[b].suit && in[j].suit == out[a].suit) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

void trace(Card A[], int N) {
    cout << A[0].suit << A[0].value;
    for (int i = 1; i < N; i++) {
        cout << " " << A[i].suit << A[i].value;
    }
    cout << endl;
}

int main() {
    int N;
    cin >> N;
    Card card0[36], card1[36], card2[36];

    for (int i = 0; i < N; i++) {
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
