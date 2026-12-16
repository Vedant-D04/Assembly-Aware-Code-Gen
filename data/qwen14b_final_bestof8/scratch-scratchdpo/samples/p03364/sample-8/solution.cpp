#include<cstdio>
using namespace std;
int n,a,b,i,j,tot,ans,mp[26],id;
char ch[305][305];
inline int calc(int x,int y){
    return (x+n)%n*(n<<1)+((y+n)%n);
}
int main(){
    scanf("%d",&n);
    for(i=1;i<=n;++i)
        scanf("%s",ch[i]+1);
    for(a=0;a<n;++a)
        for(b=0;b<n;++b){
            tot=ans=id=0;
            for(i=1;i<=n;++i)
                for(j=1;j<=n;++j)
                    if(ch[(i+a)%n+1][(j+b)%n+1]==ch[(j+a)%n+1][(i+b)%n+1]){
                        mp[ch[(i+a)%n+1][(j+b)%n+1]-'a']++;
                        tot++;
                    }
            for(i=0;i<26;++i)
                if(mp[i]>tot/2)
                    id=i+1;
            if(id){
                ans=mp[id-1]-tot/2;
                for(i=0;i<26;++i)
                    if(i!=id-1)
                        ans+=mp[i];
                printf("%d\n",ans);
            }
            else{
                for(i=1;i<=n;++i)
                    for(j=1;j<=n;++j)
                        if(ch[(i+a)%n+1][(j+b)%n+1]==ch[(j+a)%n+1][(i+b)%n+1])
                            mp[calc((i+a)%n+1,(j+b)%n+1)]++;
                for(i=1;i<=n;++i)
                    for(j=1;j<=n;++j)
                        if(ch[(i+a)%n+1][(j+b)%n+1]==ch[(j+a)%n+1][(i+b)%n+1]&&mp[calc((i+a)%n+1,(j+b)%n+1)]==tot/2)
                            ans++;
                printf("%d\n",ans);
            }
        }
}
