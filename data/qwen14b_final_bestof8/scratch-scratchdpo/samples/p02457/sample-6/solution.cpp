#include<cstdio>
#define MAXN 1000005
int n,m,a,b,c,root,ans;
int l[MAXN<<2],r[MAXN<<2],v[MAXN<<2],cnt[MAXN<<2];
void pushup(int now)
{
    v[now]=v[l[now]]+v[r[now]];
    cnt[now]=cnt[l[now]]+cnt[r[now]];
}
void update(int now,int L,int R,int pos)
{
    if(L==R){
        v[now]++;
        cnt[now]++;
        return;
    }
    int mid=(L+R)/2;
    if(pos<=mid)update(l[now],L,mid,pos);
    else update(r[now],mid+1,R,pos);
    pushup(now);
}
void query(int now,int L,int R,int l,int r)
{
    if(l<=L&&R<=r){
        ans+=v[now];
        return;
    }
    int mid=(L+R)/2;
    if(l<=mid)query(l[now],L,mid,l,r);
    if(r>mid)query(r[now],mid+1,R,l,r);
}
void del(int now,int L,int R,int pos)
{
    if(L==R){
        v[now]--;
        cnt[now]--;
        return;
    }
    int mid=(L+R)/2;
    if(pos<=mid)del(l[now],L,mid,pos);
    else del(r[now],mid+1,R,pos);
    pushup(now);
}
void print(int now,int L,int R,int l,int r)
{
    if(l<=L&&R<=r){
        for(int i=0;i<v[now];i++)printf("%d\n",L+i);
        return;
    }
    int mid=(L+R)/2;
    if(l<=mid)print(l[now],L,mid,l,r);
    if(r>mid)print(r[now],mid+1,R,l,r);
}
int main()
{
    scanf("%d",&n);
    while(n--){
        scanf("%d%d",&a,&b);
        if(a==0){
            update(root,0,MAXN-1,b);
            printf("%d\n",v[root]);
        }
        else if(a==1){
            query(root,0,MAXN-1,b,b);
            printf("%d\n",ans);
            ans=0;
        }
        else if(a==2){
            del(root,0,MAXN-1,b);
        }
        else{
            print(root,0,MAXN-1,b,c);
        }
    }
    return 0;
}
