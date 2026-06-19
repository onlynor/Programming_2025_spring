/*
  数据结构 作业06 二叉搜索树广义表形式创建 （2025.4.5
*/
#include <bits/stdc++.h>
using namespace std;

typedef int ElementType;
typedef  struct  Node{
	ElementType  data;
	struct Node  *lchild;
	struct Node  *rchild;
}BSTNode, *BSTree;

BSTree insert(BSTree bst, ElementType x) {
	if(bst == NULL) {
		BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
		node -> data = x;
		node -> lchild = NULL;
		node -> rchild = NULL;
		return node;
	} 
	if(x < bst -> data) {
		bst -> lchild = insert(bst -> lchild,x);
	}
	else if(x > bst -> data) {
		bst -> rchild = insert(bst -> rchild,x);
	}
	return bst;
}

void print(BSTree bst) {
  if(bst != NULL) {
    cout << bst->data;
    if(bst->lchild != NULL || bst->rchild != NULL) {
      cout << '(';
      print(bst->lchild);
      cout << ',';
      print(bst->rchild);
      cout << ')';
    }
  }
}

int main()
{
  int n;
  cin >> n;
  BSTree bst = NULL;
  while(n--) {
    int x;
    cin >> x;
    bst = insert(bst,x);
  }
  print(bst);
  cout << '\n';

  return 0;
}