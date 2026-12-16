#include<cstdio>
#include<algorithm>
using namespace std;
struct node{
	int val;
	node *left,*right;
}pool[200005],*rt=NULL;
int tot=0,n=0;
inline node* NewNode(int val){
	pool[++tot].val=val; pool[tot].left=pool[tot].right=NULL;
	return &pool[tot];
}
inline int get_size(node *p){
	return p==NULL?0:get_size(p->left)+get_size(p->right)+1;
}
inline node* rotate_right(node *p){
	node *q=p->left; p->left=q->right; q->right=p;
	return q;
}
inline node* rotate_left(node *p){
	node *q=p->right; p->right=q->left; q->left=p;
	return q;
}
inline node* maintain(node *p){
	if(get_size(p->left)-get_size(p->right)>1){
		if(get_size(p->left->right)-get_size(p->left->left)>0)
			p->left=rotate_left(p->left);
		return rotate_right(p);
	}
	if(get_size(p->left)-get_size(p->right)<-1){
		if(get_size(p->right->left)-get_size(p->right->right)>0)
			p->right=rotate_right(p->right);
		return rotate_left(p);
	}
	return p;
}
inline node* insert(node *p,int val){
	if(p==NULL) return NewNode(val);
	if(val<p->val) p->left=insert(p->left,val);
	else p->right=insert(p->right,val);
	return maintain(p);
}
inline int find(node *p,int val){
	if(p==NULL) return 0;
	if(p->val==val) return 1;
	if(val<p->val) return find(p->left,val);
	else return find(p->right,val);
}
inline node* del(node *p,int val){
	if(p==NULL) return NULL;
	if(val<p->val) p->left=del(p->left,val);
	else if(val>p->val) p->right=del(p->right,val);
	else{
		if(p->left==NULL||p->right==NULL) return p->left==NULL?p->right:p->left;
		node *q=p->right;
		while(q->left!=NULL) q=q->left;
		q->right=del(p->right,q->val);
		q->left=p->left;
		return maintain(q);
	}
	return maintain(p);
}
inline void dump(node *p,int L,int R){
	if(p==NULL) return;
	if(p->val>=L) dump(p->left,L,R);
	if(p->val>=L&&p->val<=R) printf("%d\n",p->val);
	if(p->val<=R) dump(p->right,L,R);
}
int main(){
	int q,x,y;
	scanf("%d",&q);
	while(q--){
		scanf("%d",&x);
		if(x==0){
			scanf("%d",&y);
			rt=insert(rt,y);
			printf("%d\n",get_size(rt));
		}
		else if(x==1){
			scanf("%d",&y);
			printf("%d\n",find(rt,y));
		}
		else if(x==2){
			scanf("%d",&y);
			rt=del(rt,y);
		}
		else{
			scanf("%d%d",&y,&x);
			dump(rt,y,x);
		}
	}
	return 0;
}
