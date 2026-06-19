/*
  数据结构 二叉搜索树 判断是否为BST
*/
#include <bits/stdc++.h>
using namespace std;

typedef int ElementType;
typedef  struct  Node{
	ElementType  data;
	struct Node  *lchild;
	struct Node  *rchild;
}BSTNode, *BSTree;

BSTree newNode(ElementType x) {
	BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
	node->data = x;
	node->lchild = NULL;
	node->rchild = NULL;
	return node;
}

BSTree create(string s) {
	stack<BSTree> path;
	int k = 0;
	BSTree bst = NULL, p = NULL;
	for(int i = 0;s[i] != '\0'; ++i) {
		if(isdigit(s[i])) {
			int val = s[i] - '0';
			for(int j = i + 1;isdigit(s[j]); ++j, ++i) {
				val = val * 10 + (s[j] - '0');
			}
			p = newNode(val);
			if(bst == NULL) bst = p;
			if(k == 1) path.top()->lchild = p;
			else if(k == 2) path.top()->rchild = p;
		}
		switch (s[i]) {
			case '(':
				path.push(p);
				k = 1;
				break;
			case ',':
				k = 2;
				break;
			case ')':
				path.pop();
				break;
		}
	}
	return bst;
}

bool isBSTree(BSTree bst,int min,int max) {
	if(bst == NULL) return true;
	if(bst->data <= min || bst->data >= max) return false;
	
	return isBSTree(bst->lchild,min,bst->data) && isBSTree(bst->rchild,bst->data,max);
} 

int main()
{
  string table;
  cin >> table;
  BSTree bst = create(table);
  if(isBSTree(bst,-1,INT_MAX)) cout << "yes\n";
  else cout << "no\n";
  return 0;
}