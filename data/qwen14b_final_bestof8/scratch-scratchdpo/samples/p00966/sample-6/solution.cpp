#include<cstdio>
int a[1000000001],n,m,p,q,x,y,h,r;
char c;
int main(){
    scanf("%d%d%d%d",&n,&m,&p,&q);
    while(m--)scanf("%d %c",&x,&c),a[x]=c;
    a[n+1]=0;
    while(p--){
        scanf("%d%d",&y,&h);
        r=y-h;
        if(r<=0)r+=n;
        while(a[y]){
            a[h]=a[y];
            y++;
            h++;
            if(h>n)h-=n;
        }
    }
    while(q--){
        scanf("%d",&x);
        if(a[x])putchar(a[x]);
        else putchar('?');
    }
}
