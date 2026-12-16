#include <stdio.h>
#include <stdlib.h>
#define MAX_N 100000

typedef struct _node {
	int v;
	struct _node *next;
} node;

node *adj[MAX_N];
int a[MAX_N], d[MAX_N], n, m;

void enqueue(int u) {
	if (d[u] == 1) return;
	d[u] = 1;
	node *t = adj[u];
	while (t != NULL) {
		enqueue(t->v);
		t = t->next;
	}
}

int main() {
	scanf("%d%d", &n, &m);
	for (int i = 0; i < n; i++) {
		scanf("%d", &a[i]);
	}
	for (int i = 0; i < m; i++) {
		int x, y;
		scanf("%d%d", &x, &y);
		node *t = (node *)malloc(sizeof(node));
		t->v = y;
		t->next = adj[x];
		adj[x] = t;
		t = (node *)malloc(sizeof(node));
		t->v = x;
		t->next = adj[y];
		adj[y] = t;
	}
	int sum = 0, count = 0;
	for (int i = 0; i < n; i++) {
		if (d[i] == 0) {
			count++;
			enqueue(i);
			sum += a[i];
		}
	}
	if (count > 1) {
		printf("Impossible\n");
	} else {
		printf("%d\n", sum);
	}
	return 0;
}
