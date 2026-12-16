#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char suit, value;
};

void bubbleSort(vector<Card>& A, int N) {
    bool swapped;
    for (int i = 0; i < N - 1; ++i) {
        swapped = false;
        for (int j = N - 1; j > i; --j) {
            if (A[j].value < A[j - 1].value) {
                swap(A[j], A[j - 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(vector<Card>& A, int N) {
    int minIndex;
    for (int i = 0; i < N - 1; ++i) {
        minIndex = i;
        for (int j = i + 1; j < N; ++j) {
            if (A[j].value < A[minIndex].value) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(A[i], A[minIndex]);
        }
    }
}

void trace(const vector<Card>& A) {
    for (int i = 0; i < A.size(); ++i) {
        cout << A[i].suit << A[i].value;
        if (i < A.size() - 1) cout << " ";
    }
    cout << endl;
}

bool isStable(const vector<Card>& in, const vector<Card>& out) {
    for (int i = 0; i < in.size(); ++i) {
        for (int j = i + 1; j < in.size(); ++j) {
            if (in[i].value == in[j].value) {
                int index1 = find(out.begin(), out.end(), in[i]) - out.begin();
                int index2 = find(out.begin(), out.end(), in[j]) - out.begin();
                if (index1 > index2) return false;
            }
        }
    }
    return true;
}

int main() {
    int N;
    cin >> N;
    vector<Card> cards(N), original(N);
    
    for (int i = 0; i < N; ++i) {
        cin >> cards[i].suit >> cards[i].value;
        original[i] = cards[i];
    }

    bubbleSort(cards, N);
    trace(cards);
    cout << (isStable(original, cards) ? "Stable" : "Not stable") << "\n";

    for (auto& card : cards) {
        card.suit = original[i].suit;
        card.value = original[i].value;
    }
    
    selectionSort(cards, N);
    trace(cards);
    cout << (isStable(original, cards) ? "Stable" : "Not stable") << "\n";

    return 0;
}
