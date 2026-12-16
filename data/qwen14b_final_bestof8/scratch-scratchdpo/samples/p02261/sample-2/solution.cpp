#include<cstdio>
#include<cstring>
int n;
char a[36][3],b[36][3];
int cmp(char a[],char b[]){
	if(a[1]>b[1]) return 1;
	else if(a[1]<b[1]) return -1;
	else return 0;
}
void bubblesort(){
	int flag=1;
	for(int i=0;i<n-1;i++){
		for(int j=n-1;j>i;j--){
			if(cmp(a[j],a[j-1])==-1){
				flag=0;
				char t[3];
				strcpy(t,a[j]);
				strcpy(a[j],a[j-1]);
				strcpy(a[j-1],t);
			}
		}
	}
	if(flag) printf("Stable\n");
	else printf("Not stable\n");
}
void selectionsort(){
	int flag=1;
	for(int i=0;i<n-1;i++){
		int min=i;
		for(int j=i+1;j<n;j++){
			if(cmp(a[j],a[min])==-1){
				min=j;
			}
		}
		if(min!=i){
			char t[3];
			strcpy(t,a[i]);
			strcpy(a[i],a[min]);
			strcpy(a[min],t);
			flag=0;
		}
	}
	if(flag) printf("Stable\n");
	else printf("Not stable\n");
}
int main(){
	scanf("%d",&n);
	for(int i=0;i<n;i++) scanf("%s",a[i]);
	for(int i=0;i<n;i++) strcpy(b[i],a[i]);
	bubblesort();
	for(int i=0;i<n;i++) printf("%s%c",a[i],i==n-1?'\n':' ');
	selectionsort();
	for(int i=0;i<n;i++) printf("%s%c",b[i],i==n-1?'\n':' ');
	return 0;
}
