/*
  数据结构 队列 顺序队列
*/
#include <bits/stdc++.h>

using namespace std;

typedef int ElementType;
typedef struct{
	ElementType *array;
	int front;      //队首位置
	int rear;       //尾指下一个位置
	int length;     //长度
	int capacity;   //总容量
}SeqQueue;

SeqQueue* createQueue(int capacity) {
  SeqQueue* Q = new SeqQueue;
  Q->array = new ElementType[capacity];
  Q->length = 0;
  Q->capacity = capacity;
  Q->rear = 0;
  Q->front = 0;
  return Q;
}

int full(SeqQueue *Q) {
  return Q -> length == Q -> capacity;
}

int push(SeqQueue *Q, ElementType x) {
  if(Q->capacity == Q->length) return 0;
  Q->array[Q->rear] = x;
  Q->rear = (Q->rear + 1) % Q->capacity;
  Q->length++;
  return 1;
}

int empty(SeqQueue *Q) {
  return Q -> rear == Q -> front;
}

int pop(SeqQueue  *Q, ElementType  *x) {
  if(Q->length != 0) {
    *x = Q->array[Q->front];
    Q->front = (Q->front + 1) % Q->capacity;
    Q->length--;
    return 1;
  }
  return 0;
}

ElementType front(SeqQueue *Q) {
  return Q -> array[Q -> front];
}

void clearQueue(SeqQueue *Q) {
  if(Q == NULL) return;
  Q -> front = 0;
  Q -> rear = 0;
  Q -> length = 0;
}

void destroyQueue(SeqQueue *Q) {
  free(Q -> array);
  free(Q);
}

int main()
{
    
  return 0;
}