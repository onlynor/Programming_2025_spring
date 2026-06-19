/*
  数据结构 二叉搜索树 插入操作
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

bool find(BSTree bst,ElementType x) {
	if(bst->data == x) return true;
	if(bst->data > x) return find(bst->lchild,x);
	if(bst->data < x) return find(bst->rchild,x);
  return false;
}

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
	string table;
	cin >> table;
	BSTree bst = create(table);
	int n;
	cin >> n;
	while(n --) {
  		int x;
  		cin >> x;
  		bst = insert(bst,x);	
  	}
  	print(bst);
  	cout << '\n';
  	return 0;
}