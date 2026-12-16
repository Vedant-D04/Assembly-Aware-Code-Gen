#include<cstdio>
#include<cstring>
char s[100010],t[100010];
int main(){
    scanf("%s%s",s,t);
    int lens=strlen(s),lent=strlen(t);
    int i=0,j=0;
    while(i<lens*lent){
        if(s[i%lens]==t[j])j++;
        if(j==lent)break;
        i++;
    }
    if(j==lent)
    printf("%d\n",i+1);
    else
    printf("-1\n");
}
