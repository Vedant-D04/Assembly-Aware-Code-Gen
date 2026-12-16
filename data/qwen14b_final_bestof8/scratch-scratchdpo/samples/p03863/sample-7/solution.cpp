#include<cstdio>
int main(){
    char s[100005];
    scanf("%s",s);
    int len=0;
    while(s[len]!='\0')len++;
    if(len%2==0)printf("Second");
    else printf("First");
}
