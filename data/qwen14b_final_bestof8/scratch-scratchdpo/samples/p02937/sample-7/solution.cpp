#include <cstdio>
using namespace std;

int n,m;
char a[100005],b[100005];

int main(){
	scanf("%s%s",a+1,b+1);
	n=strlen(a+1); m=strlen(b+1);
	int cnt=0,pos=0;
	for(int i=1;i<=m;i++){
		while(cnt*n+pos<m){
			if(a[pos%n+1]==b[i]){
				pos++; break;
			}
			cnt++;
		}
		if(pos==0){ printf("-1\n"); return 0; }
	}
	printf("%d\n",cnt*n+pos);
	return 0;
}
