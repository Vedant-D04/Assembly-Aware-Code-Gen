#include<cstdio>
#define F(x,y) ((x)+((y)-(x))/2)
using namespace std;
typedef long long ll;
const int maxn=1e5+7;
int n,m,a[maxn],b[maxn];
void merge(int l,int r){
	if(l>=r)return;
	int mid=F(l,r);
	merge(l,mid);merge(mid+1,r);
	for(int i=l,j=mid+1,k=l;k<=r;k++){
		if(i>mid)b[k]=a[j++];
		else if(j>r)b[k]=a[i++];
		else if(a[i]<a[j])b[k]=a[i++];
		else b[k]=a[j++];
	}
	for(int i=l;i<=r;i++)a[i]=b[i];
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=n;i++)
		for(int j=i;j<=n;j++){
			int l=j-i+1;
			for(int k=i;k<=j;k++)b[k-i+1]=a[k];
			merge(1,l);
			m++;
			a[m]=b[l/2+1];
		}
	merge(1,m);
	printf("%d\n",a[m/2+1]);
	return 0;
}
