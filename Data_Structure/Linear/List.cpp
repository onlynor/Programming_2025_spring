/*
  数据结构 线性表 单链表
*/
#include<bits/stdc++.h>
using namespace std;

typedef int ElementType;
typedef struct Node{
	ElementType data;
	struct Node  *next;
}Node, *LinkList;

LinkList createList() {
	LinkList head = (LinkList)malloc(sizeof(Node));
	head -> next = NULL;
	return head;
}

void printList(LinkList L) {
	LinkList p = L -> next;
	while(p != NULL) {
		cout << p -> data << ' ';
		p = p -> next;
	}
	cout << endl;
}

int getLength(LinkList L) {
	int len = 0;
	LinkList p = L;
	while(p -> next != NULL) {
		len++;
		p = p -> next;
	}
	return len;
}

void insertHead(LinkList L, ElementType x) {
	LinkList p = (LinkList)malloc(sizeof(Node));
	p -> data = x;
	p -> next = L -> next;
	L -> next = p;
}

void insertTail(LinkList L, ElementType x) {
	LinkList p = L;
	while(p -> next != NULL) {
		p = p -> next;
	}
	LinkList q = (LinkList)malloc(sizeof(Node));
	q -> data = x;
	p -> next = q;
	q -> next = NULL;
}

int insertList(LinkList L, int i, ElementType x) {
	if(i < 1) return 0;
	LinkList pre = L;
	int cnt = 0;
	while(pre && cnt < i - 1) {
		pre = pre->next;
		cnt++;
	}
	if(!pre) return 0;
	LinkList t = new Node;
	t->data = x;
	t->next = pre->next;
	pre->next = t;
	return 1;
}

Node* find(LinkList L, ElementType x) {
	LinkList p = L -> next;
	while(p != NULL) {
		if(p -> data == x) return p;
		p = p -> next;
	}
	return NULL;
}

Node* locate(LinkList L, int i) {
	int cnt = 0;
	LinkList p = L;
	while(p -> next != NULL) {
		cnt++;
		p = p -> next;
		if(cnt == i) return p;
	}
	return NULL;
}

int delNode(LinkList L, ElementType x) {
  LinkList p = L;
  LinkList t = NULL;
  while(p -> next != NULL) {
    if(p -> next -> data == x) {
        t = p -> next;
        break;
    }
    p = p -> next;
  }
  if(t != NULL) {
    p -> next = t -> next;
    free(t);
    return 1;
  }
  return 0;
}

int delNode(LinkList L, int i, ElementType *px) {
	if(i < 1) return 0;
	LinkList pre = L, p = L->next;
	int cnt = 1;
	while(p && cnt < i) {
		pre = p;
		p = p->next;
		cnt++;
	}
	if(!p) return 0;
	*px = p->data;
	pre->next = p->next;
	free(p);
	return 1;
}

void clearList(LinkList L) {
  LinkList p = L -> next;
  while(p != NULL) {
    LinkList t = p;
    p = t -> next;
    free(t);
  }
  L -> next = NULL;
}

void destroyList(LinkList L) {
  LinkList p = L -> next;
  while(p != NULL) {
    LinkList t = p;
    p = t -> next;
    free(t);
  }
  free(L);
}

int main()
{
  return 0;
}