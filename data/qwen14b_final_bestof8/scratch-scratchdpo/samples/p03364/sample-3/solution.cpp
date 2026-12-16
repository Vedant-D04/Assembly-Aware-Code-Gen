#include<cstdio>
int n,ans,a,b;
char s[301][301];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
		scanf("%s",s[i]+1);
	for(a=0;a<n;a++)
		for(b=0;b<n;b++){
			int flag=1;
			for(int i=1;i<=n;i++)
				for(int j=1;j<=n;j++)
					if(s[(i+a-1)%n+1][(j+b-1)%n+1]!=s[(j+a-1)%n+1][(i+b-1)%n+1]){
						flag=0;
						break;
					}
			ans+=flag;
		}
	printf("%d\n",ans);
	return 0;
}
