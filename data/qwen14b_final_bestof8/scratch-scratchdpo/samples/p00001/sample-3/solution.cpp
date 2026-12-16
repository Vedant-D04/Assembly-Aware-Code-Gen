#include<cstdio>
int a[10];
int main(){
	for(int i=0;i<10;++i)
		scanf("%d",&a[i]);
	int t;
	for(int i=0;i<10;++i){
		for(int j=i+1;j<10;++j){
			if(a[i]<a[j]){
				t=a[i];
				a[i]=a[j];
				a[j]=t;
			}
		}
	}
	printf("%d\n%d\n%d\n",a[0],a[1],a[2]);
	return 0;
}
