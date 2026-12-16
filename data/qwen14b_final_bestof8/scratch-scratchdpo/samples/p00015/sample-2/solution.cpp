#include <cstdio>
#include <cstring>

char num1[105], num2[105];
int len1, len2;
int result[205];

void add() {
    int carry = 0;
    memset(result, 0, sizeof(result));
    int maxlen = len1 > len2 ? len1 : len2;
    
    for(int i = 0; i < maxlen || carry; i++) {
        if(i < len1) result[i] += num1[len1-1-i] - '0';
        if(i < len2) result[i] += num2[len2-1-i] - '0';
        result[i] += carry;
        carry = result[i] / 10;
        result[i] %= 10;
    }
}

bool check_overflow() {
    int non_zero_count = 0;
    for(int i = 204; i >= 0; i--) {
        if(result[i] != 0) {
            non_zero_count++;
            if(non_zero_count > 80) return true;
        }
    }
    return false;
}

int main() {
    int N;
    scanf("%d", &N);
    while(N--) {
        scanf("%s %s", num1, num2);
        len1 = strlen(num1);
        len2 = strlen(num2);
        add();
        if(check_overflow()) {
            printf("overflow\n");
        } else {
            bool leading_zero = true;
            for(int i = 204; i >= 0; i--) {
                if(result[i] != 0) leading_zero = false;
                if(!leading_zero) printf("%d", result[i]);
            }
            printf("\n");
        }
    }
    return 0;
}
