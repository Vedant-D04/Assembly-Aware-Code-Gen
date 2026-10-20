#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Piece {
    int A, B, C, D;
};

bool canArrangePieces(int N, int H, vector<Piece>& pieces) {
    // Sort pieces based on their center part's height
    sort(pieces.begin(), pieces.end(), [&](const Piece& p1, const Piece& p2) {
        return p1.A + p1.B < p2.A + p2.B;
    });

    // Check if we can place all pieces without overlapping
    for (int i = 0; i < N; ++i) {
        int leftHeight = pieces[i].C + pieces[i].A;
        int rightHeight = pieces[i].D + pieces[i].B;
        if (leftHeight > H || rightHeight > H) {
            return false;
        }
    }

    return true;
}

int main() {
    int N, H;
    cin >> N >> H;
    vector<Piece> pieces(N);
    for (int i = 0; i < N; ++i) {
        cin >> pieces[i].A >> pieces[i].B >> pieces[i].C >> pieces[i].D;
    }

    if (canArrangePieces(N, H, pieces)) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }

    return 0;
}
