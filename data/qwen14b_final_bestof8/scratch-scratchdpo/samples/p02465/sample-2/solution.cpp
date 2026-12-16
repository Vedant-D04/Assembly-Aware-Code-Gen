#include<cstdio>
int main(){
    int n,m,i,j;
    scanf("%d",&n);
    int a[n];
    for(i=0;i<n;i++)
        scanf("%d",&a[i]);
    scanf("%d",&m);
    int b[m];
    for(i=0;i<m;i++)
        scanf("%d",&b[i]);
    i=j=0;
    while(i<n&&j<m){
        if(a[i]<b[j])
            printf("%d\n",a[i]),i++;
        else if(a[i]>b[j])
            j++;
        else
            i++,j++;
    }
    while(i<n)
        printf("%d\n",a[i++]);
}
