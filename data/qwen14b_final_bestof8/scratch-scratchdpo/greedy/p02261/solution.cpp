#include<cstdio>
#include<algorithm>
using namespace std;
struct card{
	char suit,value;
}a[36],b[36];
bool cmp(card x,card y){
	return x.value<y.value;
}
int main(){
	int n;
	scanf("%d",&n);
	for(int i=0;i<n;i++){
		scanf("%c%c",&a[i].suit,&a[i].value);
		b[i]=a[i];
	}
	for(int i=0;i<n-1;i++)
		for(int j=n-1;j>i;j--)
			if(a[j].value<a[j-1].value){
				card t=a[j];
				a[j]=a[j-1];
				a[j-1]=t;
			}
	bool flag=true;
	for(int i=0;i<n-1;i++)
		if(a[i].value==a[i+1].value&&a[i].suit>a[i+1].suit){
			flag=false;
			break;
		}
	for(int i=0;i<n;i++)
		printf("%c%c ",a[i].suit,a[i].value);
	if(flag)printf("Stable\n");
	else printf("Not stable\n");
	int mini;
	for(int i=0;i<n-1;i++){
		mini=i;
		for(int j=i+1;j<n;j++)
			if(b[j].value<b[mini].value)
				mini=j;
		card t=b[i];
		b[i]=b[mini];
		b[mini]=t;
	}
	flag=true;
	for(int i=0;i<n-1;i++)
		if(b[i].value==b[i+1].value&&b[i].suit>b[i+1].suit){
			flag=false;
			break;
		}
	for(int i=0;i<n;i++)
		printf("%c%c ",b[i].suit,b[i].value);
	if(flag)printf("Stable\n");
	else printf("Not stable\n");
	return 0;
}
