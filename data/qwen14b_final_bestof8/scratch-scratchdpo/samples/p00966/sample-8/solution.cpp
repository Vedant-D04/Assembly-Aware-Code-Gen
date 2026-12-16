#include<cstdio>
#define N 1000010
char s[N],ans[N];
int n,a,b,q,x,y,h,p,l,r;
main(){
scanf("%d%d%d%d",&n,&a,&b,&q);
for(x=1;x<=a;x++){
	scanf("%d %c",&y,&s[y]);
	ans[y]=s[y];
}
for(y=1;y<=b;y++){
	scanf("%d %d",&x,&h);
	if(h==0){
		for(l=x;l<=n;l++){
			if(ans[l])break;
		}
		for(r=l;r<=n;r++){
			if(!ans[r])break;
		}
		l--,r--;
		h=r-l;
	}
	for(;x<=n;x++){
		if(x+h>n)break;
		if(s[x]){
			if(s[x+h]!=s[x])return puts("-1"),0;
		}
		s[x+h]=s[x];
		ans[x+h]=s[x];
	}
}
while(q--){
	scanf("%d",&x);
	printf("%c",ans[x]?ans[x]:'?');
}
puts("");
}
