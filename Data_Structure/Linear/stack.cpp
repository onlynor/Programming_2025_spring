/*
  数据结构 栈 顺序栈
*/
#include<bits/stdc++.h>
using namespace std;

typedef int ElementType;
typedef struct
{
    ElementType *array; //存放栈数据
    int top;	 		//栈顶
    int capacity;  		//容量
} SeqStack;

SeqStack* createStack(int capacity) {
  SeqStack* s = (SeqStack*)malloc(sizeof(SeqStack));
  s -> array = (ElementType*)malloc(sizeof(ElementType) * capacity);
  s -> capacity = capacity;
  s -> top = -1;
  return s;
}

int full(SeqStack *S) {
    if(S -> top >= S -> capacity - 1) return 1;
    return 0;
}

int push(SeqStack *S, ElementType x) {
    if(S -> top >= S -> capacity - 1) return 0;
    S -> top ++;
    S -> array[S -> top] = x;
    return 1;
}

int empty(SeqStack *S) {
    if(S -> top < 0) return 1;
    return 0;
}

int pop(SeqStack *S) {
    if(S -> top < 0) return 0;
    S -> top --;
    return 1;
}

ElementType top(SeqStack *S) {
    return S -> array[S -> top];
}

void clearStack(SeqStack *S) {
    S -> top = -1;
}

void destroyStack(SeqStack *S) {
    free(S -> array);
    free(S);
}

int main()
{
    
  return 0;
}