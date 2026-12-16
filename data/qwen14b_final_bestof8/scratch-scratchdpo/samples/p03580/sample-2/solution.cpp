#include<cstdio>
using namespace std;
int n,a[500001],t=0;
char c;
int main(){
	scanf("%d %c",&n,&c);
	for(int i=1;i<n;i++){
		a[i]=a[i-1];
		if(c=='1'){
			t++;
			if(t>=3)a[i]++;
			if(i>1&&c=='0'&&a[i-2]>0&&a[i-1]>0){
				a[i]-=2;
				a[i-2]--;
			}
		}
		else t=0;
		scanf("%c",&c);
	}
	printf("%d",a[n-1]);
	return 0;
}
