#include<cstdio>
#include<cstring>
using namespace std;
int n;
char s[100];
char ss[100],tt[100];
struct node{
	int v;
	char s[10];
}a[100];

void bubble_sort(node*a){
	for(int i=0;i<n-1;i++){
		for(int j=n-1;j>i;j--){
			if(a[j].v<a[j-1].v){
				node t=a[j];
				a[j]=a[j-1];
				a[j-1]=t;
			}
		}
	}
}

void selection_sort(node*a){
	for(int i=0;i<n-1;i++){
		int min=i;
		for(int j=i+1;j<n;j++){
			if(a[j].v<a[min].v)
				min=j;
		}
		node t=a[min];
		a[min]=a[i];
		a[i]=t;
	}
}

bool check_stable(node*a,node*b){
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++){
			if(a[i].v==b[j].v&&strcmp(a[i].s,a[j].s)!=0)
				return false;
		}
	}
	return true;
}

int main(){
	scanf("%d",&n);
	for(int i=0;i<n;i++){
		scanf("%s",a[i].s);
		a[i].v=a[i].s[1]-'0';
		ss[i]=a[i].s[0];
		tt[i]=a[i].s[0];
	}
	
	bubble_sort(a);
	for(int i=0;i<n;i++){
		printf("%s ",a[i].s);
	}
	printf("\n");
	if(check_stable(a,b))
		printf("Stable\n");
	else
		printf("Not stable\n");
	
	selection_sort(a);
	for(int i=0;i<n;i++){
		printf("%s ",a[i].s);
	}
	printf("\n");
	if(check_stable(a,b))
		printf("Stable\n");
	else
		printf("Not stable\n");
	
	return 0;
}
