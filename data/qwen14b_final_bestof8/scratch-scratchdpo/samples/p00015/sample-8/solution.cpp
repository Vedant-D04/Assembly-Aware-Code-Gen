#include <cstdio>
#define MAX_DIGITS 102
char num1[MAX_DIGITS], num2[MAX_DIGITS];
int main(){
    int T;
    scanf("%d", &T);
    while(T--){
        int len1=0, len2=0;
        scanf("%s%s", num1+1, num2+1);
        for(int i=1; num1[i]; i++, len1++);
        for(int i=1; num2[i]; i++, len2++);
        if(len1+len2>MAX_DIGITS-2){
            printf("overflow\n");
            continue;
        }
        char ans[MAX_DIGITS]={0};
        int carry=0;
        int len=max(len1, len2);
        for(int i=len1, j=len2, k=0; i>0 || j>0 || carry>0; i--, j--, k++){
            int n1=i>0?num1[i]-'0':0;
            int n2=j>0?num2[j]-'0':0;
            int sum=n1+n2+carry;
            ans[k]=sum%10+'0';
            carry=sum/10;
        }
        for(int i=len-1; i>=0; i--){
            printf("%c", ans[i]);
        }
        printf("\n");
    }
}
