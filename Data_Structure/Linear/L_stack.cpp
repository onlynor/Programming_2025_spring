/*
  数据结构 栈 链式栈
*/
#include<bits/stdc++.h>
using namespace std;

typedef int ElementType;
typedef struct Node
{
    ElementType data;
    struct Node *next;
} Node, *LinkStack;

LinkStack createStack() {
  LinkStack S = (LinkStack)malloc(sizeof(Node));
  S -> next = NULL;
  return S;
}

int push(LinkStack S, ElementType x) {
  LinkStack p = (LinkStack)malloc(sizeof(Node));
  if(p == NULL) return 0;
  p -> data = x;
  p -> next = S -> next;
  S -> next = p;
  return 1;
}

int empty(LinkStack S) {
  if(S -> next == NULL) return 1;
  return 0;
}

int pop(LinkStack S) {
  if(S -> next == NULL) return 0;
  LinkStack p = S -> next;
  S -> next = p -> next;
  free(p);
  return 1;
}

ElementType getTop(LinkStack S) {
  return S -> next -> data;
}

void clearStack(LinkStack S) {
  LinkStack p = S -> next;
  if(p == NULL) return;
  while(p != NULL) {
    LinkStack t = p;
    p = p -> next;
    free(t);
  }
  S -> next = NULL;
}

void destroyStack(LinkStack S) {
  LinkStack p = S -> next;
  if(p == NULL) return;
  while(p != NULL) {
    LinkStack t = p;
    p = p -> next;
    free(t);
  }
  free(S);
}

int main()
{
  return 0;
}