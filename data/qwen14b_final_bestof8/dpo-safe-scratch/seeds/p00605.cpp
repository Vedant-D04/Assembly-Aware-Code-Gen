#include <iostream>
#include <stdlib.h>

using namespace std;

int main(int argc, char **argv)
{
	int *a, n, k, t;
	
	while(1){
		cin >> n >> k;
		if(n == 0){
			break;
		}
		
		if(k == 1){
			a = (int *)calloc(2, sizeof(int));
		} else {
			a = (int *)calloc(k, sizeof(int));
		}
		
		for(int i = 0; i < k; i++){
			cin >> t;
			a[i] = t;
		}
		
		for(int i = 0; i < n; i++){
			for(int j = 0; j < k; j++){
				cin >> t;
				a[j] -= t;
			}
		}
		
		t = 0;
		for(int i = 0; i < k; i++){
			if(a[i] < 0){
				t = 1;
				break;
			}
		}
		
		cout << ((t == 0)? "Yes" : "No") << '\n';
		
		free(a);
	}
	return 0;
}