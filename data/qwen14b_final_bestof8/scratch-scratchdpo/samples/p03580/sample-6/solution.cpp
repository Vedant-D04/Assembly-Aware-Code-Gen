#include <stdio.h>
int main(){
	int n;
	char a[500005];
	scanf("%d%s",&n,a);
	int t=0,c=0;
	for(int i=0;i<n;i++){
		if(a[i]=='1'){
			t++;
			if(t==3){
				c++;
				t=1;
			}
		}else{
			t=0;
		}
	}
	printf("%d\n",c);
	return 0;
}
