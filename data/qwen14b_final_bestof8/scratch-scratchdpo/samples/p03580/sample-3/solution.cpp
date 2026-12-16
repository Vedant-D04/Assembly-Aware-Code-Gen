#include<cstdio>
using namespace std;
int n,m,a,b,c,ans;
char ch;
int main(){
	scanf("%d",&n);
	while(n--){
		scanf(" %c",&ch);
		if(ch=='0')ans+=a;b=a;a=0;
		else ++a;
	}
	printf("%d\n",ans);
	return 0;
}
