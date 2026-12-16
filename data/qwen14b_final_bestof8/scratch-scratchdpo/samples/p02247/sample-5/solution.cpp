#include<cstdio>
int main(){
	char a[1005],b[1005];
	int i,j,n,m,flag=0;
	gets(a);
	gets(b);
	n=strlen(a);m=strlen(b);
	for(i=0;i<n;i++){
		if(a[i]==b[0]){
			flag=1;
			for(j=1;j<m;j++){
				if(a[i+j]!=b[j]){
					flag=0;break;
				}
			}
			if(flag==1) printf("%d\n",i);
		}
	}
	return 0;
}
