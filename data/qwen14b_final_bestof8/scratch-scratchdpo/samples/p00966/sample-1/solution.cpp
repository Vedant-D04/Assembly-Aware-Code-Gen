#include<cstdio>
char s[1000000001];
int main(){
	int n,a,b,q,x;
	char c;
	scanf("%d%d%d%d",&n,&a,&b,&q);
	while(a--){
		scanf("%d %c",&x,&c);
		s[x]=c;
	}
	while(b--){
		int y,h;
		scanf("%d%d",&y,&h);
		for(int i=0;y+i<=n;i++){
			if(h+i>n||s[y+i]==0||s[h+i]==0)break;
			s[y+i]=s[h+i];
		}
	}
	while(q--){
		scanf("%d",&x);
		if(s[x])putchar(s[x]);
		else putchar('?');
	}
	return 0;
}
