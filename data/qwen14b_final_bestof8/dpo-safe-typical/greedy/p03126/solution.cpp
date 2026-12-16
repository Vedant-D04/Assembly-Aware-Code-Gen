#include <iostream>
#include <bitset>
#include <cstdio>

using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    bitset<30> liked_by_all(0);
    bitset<30> current_likes(0);

    for (int i = 0; i < n; ++i) {
        int k;
        scanf("%d", &k);
        current_likes.reset();
        for (int j = 0; j < k; ++j) {
            int food;
            scanf("%d", &food);
            current_likes.set(food - 1);
        }
        if (i == 0) {
            liked_by_all = current_likes;
        } else {
            liked_by_all &= current_likes;
        }
    }

    int count = liked_by_all.count();
    printf("%d\n", count);

    return 0;
}
