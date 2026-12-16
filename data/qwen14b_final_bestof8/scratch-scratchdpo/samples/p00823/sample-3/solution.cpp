#include <cstdio>
#include <cstring>

int atomic_weight[300];

int main() {
    char str[100];
    while (scanf("%s", str) && strcmp(str, "END_OF_FIRST_PART")) {
        int weight;
        scanf("%d", &weight);
        if (strlen(str) == 1) atomic_weight[(int)str[0]] = weight;
        else atomic_weight[((int)str[0]) * 256 + (int)str[1]] = weight;
    }
    while (scanf("%s", str) && str[0] != '0') {
        long long ans = 0;
        int n = strlen(str), flag = 1;
        for (int i = 0; i < n; ++i) {
            if (flag) {
                if (i + 1 < n && atomic_weight[((int)str[i]) * 256 + (int)str[i + 1]]) {
                    ans += atomic_weight[((int)str[i]) * 256 + (int)str[i + 1]];
                    ++i;
                } else if (atomic_weight[(int)str[i]]) {
                    ans += atomic_weight[(int)str[i]];
                } else {
                    flag = 0;
                    break;
                }
            } else {
                if (str[i] >= '2' && str[i] <= '9') {
                    int cnt = 0;
                    while (i < n && str[i] >= '0' && str[i] <= '9') {
                        cnt = cnt * 10 + str[i] - '0';
                        ++i;
                    }
                    ans *= cnt;
                }
                --i;
            }
        }
        if (flag) printf("%lld\n", ans);
        else puts("UNKNOWN");
    }
    return 0;
}
