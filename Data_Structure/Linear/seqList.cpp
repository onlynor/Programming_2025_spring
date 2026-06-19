/*
  数据结构 线性表 顺序表
*/
#include<bits/stdc++.h>
using namespace std;

typedef int ElementType;
typedef struct{
	ElementType *array; //存放数据的指针
	int length;	 		//已有数据个数
	int capacity;  		//容量
}SeqList;

SeqList* createList(int capacity) {
  SeqList* L = new SeqList;
  L -> array = new ElementType[capacity];
  L -> length = 0;
  L -> capacity = capacity;
  return L;
}

int isEmpty(SeqList* L) {
  return L -> length == 0;
} 

void printList(SeqList *L) {
  if(L -> length == 0) return;
  for(int i = 0;i < L -> length; ++i) {
    if(i > 0) cout << ' ';
    cout << L -> array[i];
  }
  cout << '\n';
}

int getLength(SeqList *L) {
  return L -> length;
}

int insertList(SeqList *L, int i, ElementType x) {
	if(i < 1 || i > L->length + 1 || L->length == L->capacity) return 0;
	for(int j = L->length;j >= i; --j) {
		L->array[j] = L->array[j - 1];
	}
	L->array[i - 1] = x;
	L->length++;
	return 1;
}

int find(SeqList *L, ElementType x) {
  if(L -> length == 0) return -1;
  for(int i = 0;i < L -> length; ++i) {
    if(L -> array[i] == x) return i + 1;
  }
  return -1;
}

int getElement(SeqList *L, int i, ElementType *p) {
  if(L -> length == 0) return 0;
  if(i < 1 || i > L -> length) return 0;
  *p = L -> array[i - 1];
  return 1;
}

int delElement(SeqList *L, int i, ElementType *p) {
  if(L -> length == 0) return 0;
  if(i < 1 || i > L -> length) return 0;
  *p = L -> array[i - 1];
  for(int j = i - 1;j < L -> length - 1; ++j) {
    L -> array[j] = L -> array[j + 1];
  }
  L -> length --;
  return 1;
}

void delRepeatElement(SeqList *L) {
	int k = 0;
	for(int i = 0;i < L->length; ++i) {
		bool found = false;
		for(int j = 0;j < k; ++j) {
			if(L->array[j] == L->array[i]) found = true;
		}
		if(!found) L->array[k++] =  L->array[i];
	} 
	L->length = k;
}

void clearList(SeqList *L) {
  L -> length = 0;
}

void mergeList(SeqList *LA, SeqList *LB, SeqList *LC) {
	int i = 0, j = 0, k = 0;
	while(i < LA->length && j < LB->length) {
		if(LA->array[i] <= LB->array[j]) {
			LC->array[k++] = LA->array[i++];
		}
		else {
			LC->array[k++] = LB->array[j++];
		}
	}
	while(i < LA->length) {
		LC->array[k++] = LA->array[i++];
	}
	while(j < LB->length) {
		LC->array[k++] = LB->array[j++];
	}
	LC->length = k;
} 

void destroyList(SeqList *L) {
  delete []L -> array;
  delete L;
}

int main()
{
  SeqList *L=createList(100);
  return 0;
}