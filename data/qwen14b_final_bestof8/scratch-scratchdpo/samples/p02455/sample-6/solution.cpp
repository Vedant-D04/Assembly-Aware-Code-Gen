#include<cstdio>
int st[1000001],c,n,x;
char t[2];
int main(){
	scanf("%d",&n);
	while(n--){
		scanf("%s%d",t,&x);
		if(t[0]=='0'){
			c+=st[x]==0;
			st[x]=1;
			printf("%d\n",c);
		}
		else
			printf("%d\n",st[x]);
	}
}
