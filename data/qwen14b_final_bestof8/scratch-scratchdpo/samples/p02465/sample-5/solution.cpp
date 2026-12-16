#include<cstdio>
int A,B,a[200001],b[200001];
int main(){
	scanf("%d",&A);
	for(int i=0;i<A;i++)scanf("%d",a+i);
	scanf("%d",&B);
	for(int i=0;i<B;i++)scanf("%d",b+i);
	int pa=0,pb=0;
	while(pa<A){
		if(a[pa]==b[pb]){
			pa++,pb++;
			continue;
		}
		if(a[pa]<b[pb]||pb>=B){
			printf("%d\n",a[pa]);
			pa++;
			continue;
		}
		if(a[pa]>b[pb]){
			pb++;
			continue;
		}
	}
	return 0;
}
