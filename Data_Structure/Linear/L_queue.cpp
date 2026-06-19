/*
  数据结构 队列 链式队列
*/
#include<bits/stdc++.h>
using namespace std;

typedef int ElementType;
typedef struct Node
{
    ElementType data;
    struct Node *next;
} QNode;
typedef struct
{
    QNode *front; //队首
    QNode *rear;  //队尾
} LinkQueue;

LinkQueue* createQueue() {
  LinkQueue* L = (LinkQueue*)malloc(sizeof(LinkQueue));
  L -> front = NULL;
  L -> rear = NULL;
  return L;
}

int push(LinkQueue *Q, ElementType x) {
  QNode* node = (QNode*)malloc(sizeof(QNode));
  if(node == NULL) return 0;
  node -> data = x;
  node -> next = NULL;
  if(Q -> front == NULL) Q -> front = node;
  if(Q -> rear == NULL) Q -> rear = node;
  else {
    Q -> rear -> next = node;
    Q -> rear = node;
  }
  return 1;
}

int empty(LinkQueue *Q) {
	if(Q -> rear == NULL && Q -> front == NULL) return 1;
	return 0;
}

int pop(LinkQueue *Q) {
	if(Q -> rear == NULL && Q -> front == NULL) return 0;
	QNode* t = Q -> front;
	Q -> front = t -> next;
	free(t);
	return 1;
}

ElementType front(LinkQueue *Q) {
	return Q -> front -> data;
}

void clearQueue(LinkQueue *Q) {
	if(Q -> rear == NULL && Q -> front == NULL) return;
	while(Q -> front != Q -> rear) {
		QNode* t = Q -> front;
		Q -> front = t -> next;
		free(t);
	}
	free(Q -> front);
	Q -> front = NULL;
	Q -> rear = NULL;
}

void destroyQueue(LinkQueue *Q) {
	if(Q -> rear == NULL && Q -> front == NULL) return;
	while(Q -> front != Q -> rear) {
		QNode* t = Q -> front;
		Q -> front = t -> next;
		free(t);
	}
	free(Q -> front);
	Q -> front = NULL;
	Q -> rear = NULL;
}

int main()
{
  return 0;
}