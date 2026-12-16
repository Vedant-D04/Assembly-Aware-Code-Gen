#include<cstdio>
char a[100001];
int main(){
	int n;
	scanf("%d",&n);
	scanf("%s",a);
	int f=0;
	for(int i=0;i<n;i++){
		if(a[i]=='o'){
			if(f==0){
				f=1;
				a[i]='S';
			}
			else if(f==1){
				f=2;
				a[i]='W';
			}
			else if(f==2){
				f=1;
				a[i]='S';
			}
			else{
				f=2;
				a[i]='W';
			}
		}
		else{
			if(f==0){
				f=2;
				a[i]='W';
			}
			else if(f==1){
				f=2;
				a[i]='W';
			}
			else if(f==2){
				f=1;
				a[i]='S';
			}
			else{
				f=1;
				a[i]='S';
			}
		}
	}
	if(a[n-1]==a[0]){
		if(a[0]=='o'&&f!=1)
			printf("-1");
		else if(a[0]=='x'&&f!=2)
			printf("-1");
		else
			printf("%s",a);
	}
	else{
		if(a[0]=='o'&&f!=2)
			printf("-1");
		else if(a[0]=='x'&&f!=1)
			printf("-1");
		else
			printf("%s",a);
	}
}
