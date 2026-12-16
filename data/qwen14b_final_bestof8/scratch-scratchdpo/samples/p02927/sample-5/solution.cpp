#include<cstdio>
int main(){
	int m,d;
	scanf("%d%d",&m,&d);
	int ans=0;
	for(int i=2;i<=9;++i)
		for(int j=2;j<=9;++j)
			if(i*j<=m&&i*10+j<=d)
				++ans;
	printf("%d",ans);
}
