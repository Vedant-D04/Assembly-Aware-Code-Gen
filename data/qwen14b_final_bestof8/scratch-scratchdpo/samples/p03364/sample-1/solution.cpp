#include<stdio.h>
int n;
char s[305][305];
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        scanf("%s",s[i]);
    int ans=0;
    for(int a=0;a<n;a++)
        for(int b=0;b<n;b++){
            int ok=1;
            for(int i=0;i<n;i++)
                for(int j=0;j<n;j++)
                    if(s[(i+a)%n][(j+b)%n]!=s[(j+a)%n][(i+b)%n]){
                        ok=0;
                        break;
                    }
            if(ok)
                ans++;
        }
    printf("%d",ans);
}
