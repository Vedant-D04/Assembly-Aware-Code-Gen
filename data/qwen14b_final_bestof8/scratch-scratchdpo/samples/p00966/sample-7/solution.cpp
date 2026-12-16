#include<cstdio>
int n,a,b,q,x[1001],z[1001];
char c[1001],ans[1000000001];
struct node{
	int l,r;
	int fa,d;
	int ch[2];
}tr[10000001];
int root,tot,rt[10000001];
void insert(int &o,int p,int k){
	if(!o) o=++tot,tr[o].l=tr[o].r=p,tr[o].d=k;
	else{
		int mid=(tr[o].l+tr[o].r)>>1;
		if(p<=mid) insert(tr[o].ch[0],p,k);
		else insert(tr[o].ch[1],p,k);
		tr[o].d=tr[tr[o].ch[0]].d+tr[tr[o].ch[1]].d;
	}
}
void pushdown(int o){
	if(tr[o].d){
		if(!tr[o].ch[0]) tr[o].ch[0]=++tot,tr[tr[o].ch[0]].l=tr[o].l,tr[tr[o].ch[0]].r=tr[o].r;
		if(!tr[o].ch[1]) tr[o].ch[1]=++tot,tr[tr[o].ch[1]].l=tr[o].l,tr[tr[o].ch[1]].r=tr[o].r;
		tr[tr[o].ch[0]].d+=tr[o].d;
		tr[tr[o].ch[1]].d+=tr[o].d;
		tr[tr[o].ch[0]].fa=tr[tr[o].ch[1]].fa=o;
		tr[tr[o].ch[0]].r=tr[tr[o].ch[1]].l=mid;
		tr[tr[o].ch[0]].l=tr[o].l,tr[tr[o].ch[1]].r=tr[o].r;
		tr[o].d=0;
	}
}
void modify(int &o,int L,int R,int d){
	if(L==tr[o].l&&R==tr[o].r){
		tr[o].d+=d;
		return;
	}
	pushdown(o);
	int mid=(tr[o].l+tr[o].r)>>1;
	if(R<=mid) modify(tr[o].ch[0],L,R,d);
	else if(L>mid) modify(tr[o].ch[1],L,R,d);
	else modify(tr[o].ch[0],L,mid,d),modify(tr[o].ch[1],mid+1,R,d);
	tr[o].d=tr[tr[o].ch[0]].d+tr[tr[o].ch[1]].d;
}
int query(int &o,int L,int R){
	if(L==tr[o].l&&R==tr[o].r){
		return tr[o].d;
	}
	pushdown(o);
	int mid=(tr[o].l+tr[o].r)>>1;
	if(R<=mid) return query(tr[o].ch[0],L,R);
	else if(L>mid) return query(tr[o].ch[1],L,R);
	else return query(tr[o].ch[0],L,mid)+query(tr[o].ch[1],mid+1,R);
}
int main(){
	scanf("%d%d%d%d",&n,&a,&b,&q);
	for(int i=1;i<=a;i++) scanf("%d %c",&x[i],&c[i]);
	for(int i=1;i<=b;i++){
		int y,h;
		scanf("%d %d",&y,&h);
		modify(rt[y],y,n,1);
		if(h) modify(rt[h],h,y-h,1);
	}
	for(int i=1;i<=q;i++) scanf("%d",&z[i]);
	for(int i=1;i<=n;i++){
		ans[i]='?';
		if(query(rt[i],i,i)){
			int t=0;
			while(t<=a&&x[t+1]<=i) t++;
			ans[i]=c[t];
		}
	}
	for(int i=1;i<=q;i++) putchar(ans[z[i]]);
	return 0;
}
