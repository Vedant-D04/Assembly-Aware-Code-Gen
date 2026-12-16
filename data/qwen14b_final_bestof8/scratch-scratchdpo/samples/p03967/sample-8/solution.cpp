#include<stdio.h>
int n;
char s[100005];
int main(){
    scanf("%s",s+1);
    for(n=1;s[n];n++);
    int ans=0;
    int rock=0,paper=0;
    for(int i=1;i<=n;i++){
        if(s[i]=='g'){
            if(paper>0){
                paper--;
                ans++;
            }
            else{
                rock++;
            }
        }
        else{
            paper++;
            if(rock>paper){
                rock--;
                ans++;
            }
        }
    }
    printf("%d",ans);
}
