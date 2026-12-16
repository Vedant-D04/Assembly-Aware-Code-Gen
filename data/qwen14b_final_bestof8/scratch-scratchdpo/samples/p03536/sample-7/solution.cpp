#include <cstdio>
#include <algorithm>
using namespace std;

struct Participant {
    int H, P;
};

bool compare(Participant a, Participant b) {
    if (a.H == b.H) {
        return a.P > b.P;
    }
    return a.H < b.H;
}

int main() {
    int N;
    scanf("%d", &N);
    Participant participants[N];
    for (int i = 0; i < N; i++) {
        scanf("%d %d", &participants[i].H, &participants[i].P);
    }
    sort(participants, participants + N, compare);
    long long current_height = 0;
    int count = 0;
    for (int i = 0; i < N; i++) {
        if (current_height <= participants[i].H) {
            current_height += participants[i].P;
            count++;
        }
    }
    printf("%d\n", count);
    return 0;
}
