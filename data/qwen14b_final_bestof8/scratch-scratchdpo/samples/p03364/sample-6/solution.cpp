#include<cstdio>
using namespace std;
int n;
char s[310][310];
int main(){
scanf("%d",&n);
for(int i=0;i<n;i++)scanf("%s",s[i]);
int ans=0;
for(int i=0;i<n;i++){
	for(int j=0;j<n;j++){
		int flag=1;
		for(int k=0;k<n;k++){
			for(int l=0;l<n;l++){
				if(s[(k+i)%n][(l+j)%n]!=s[(l+i)%n][(k+j)%n]){
					flag=0;
					break;
				}
			}
			if(!flag)break;
		}
		ans+=flag;
	}
}
printf("%d\n",ans);
return 0;
}
