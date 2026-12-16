#include<cstdio>
const int N=1000005;
int a[N],n,m,tot,rt,ls[N*20],rs[N*20],sz[N*20];
inline void pushup(int &p,int l,int r){
	if(p==0) p=++tot;
	sz[p]=sz[ls[p]]+sz[rs[p]];
}
void insert(int &p,int l,int r,int v){
	if(p==0) p=++tot;
	if(l==r){ sz[p]++; return; }
	int mid=l+r>>1;
	if(v<=mid) insert(ls[p],l,mid,v);
	else insert(rs[p],mid+1,r,v);
	pushup(p,l,r);
}
int find(int p,int l,int r,int v){
	if(p==0) return 0;
	if(l==r) return sz[p];
	int mid=l+r>>1;
	if(v<=mid) return find(ls[p],l,mid,v);
	else return find(rs[p],mid+1,r,v);
}
int main(){
	scanf("%d",&m);
	while(m--){
		scanf("%d%d",&t,&a[0]);
		if(t==0){
			insert(rt,1,N,a[0]);
			printf("%d\n",sz[rt]);
		}
		else{
			printf("%d\n",find(rt,1,N,a[0]));
		}
	}
	return 0;
}
