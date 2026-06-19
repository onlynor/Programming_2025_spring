/*
  数据结构 堆 二叉堆与堆排序
*/
#include <bits/stdc++.h>
using namespace std;

typedef int ElementType;
typedef struct{
	ElementType *data; //数据
	int size;	 		//大小
	int capacity;  		//容量
}HNode, *Heap;

Heap createHeap(int capacity) {
  HNode* h = (HNode*)malloc(sizeof(HNode));
  if(h == NULL) return NULL;
  h -> size = 0;
  h -> capacity = capacity;
  h -> data = (ElementType*)malloc((capacity + 1) * sizeof(ElementType));
  if(h -> data == NULL) {
    free(h);
    return NULL;
  }
  return h;
}

int parent(int i) {
	return i/2;
}

int left(int i) {
	return 2 * i;
}

int right(int i) {
	return 2 * i + 1; 
}

int full(Heap H) {
	return H -> size == H -> capacity; 
}

int empty(Heap H) {
	if(H == NULL) return 1;
	if(H -> size == 0) return 1;
	else return 0;
}

void swap(Heap H, int i, int j) {
	ElementType temp;
	temp = H -> data[i];
	H -> data[i] = H -> data[j];
	H -> data[j] = temp;  
}

void increase(Heap H, int i, ElementType x) {
	if(x > H -> data[i]) {
		H -> data[i] = x;
		while(i/2 > 0) {
			if(H -> data[i/2] < H -> data[i]) swap(H,i,i/2);
			i /= 2;
		}
	}
}

int insert(Heap H, ElementType x) {
	if(H -> size == H -> capacity) return 0;
	H -> data[++ (H->size)] = x;
	int k = H -> size;
	int i = k/2;
	while(i > 0) {
		if(H -> data[i] < H -> data[k]) {
			ElementType temp;
			temp = H -> data[k];
			H -> data[k] = H -> data[i];
			H -> data[i] = temp; 
		}
		i /= 2;
	}
	return 1;
}

void heapify(Heap H,int i) {
	if(i < 1 || i > H->size) return;
	int l = 2*i;
	int r = 2*i+1;
	int maxindex = i;
	if(l <= H->size && H->data[l] > H->data[maxindex]) maxindex = l;
	if(r <= H->size && H->data[r] > H->data[maxindex]) maxindex = r;

	if(maxindex != i) {
		int t = H->data[i];
		H->data[i] = H->data[maxindex];
		H->data[maxindex] = t;
		heapify(H,maxindex);
	}
}

void initHeap(Heap H, ElementType data[], int n) {
	for(int i = 1;i <= n; ++i) {
		H->data[i] = data[i];
	}
	H->size = n;
	for(int i = n / 2;i > 0; --i) {
		heapify(H,i);
	}
}

void heapSort(Heap H) {
	int n = H->size;
	for(int i = H->size;i > 1; --i) {
		ElementType temp;
		temp = H -> data[1];
		H -> data[1] = H -> data[i];
		H -> data[i] = temp;
		H->size--;
		heapify(H,1);
	}
	H->size = n;
}

ElementType front(Heap H) {
	return H->data[1];
}

int push(Heap H,ElementType x) {
	if(H->capacity == H->size) return 0;
	H->size ++;
	H->data[H->size] = x;
	int i = H->size;
	while(i > 1 && H->data[i / 2] < H->data[i]) {
		ElementType temp;
		temp = H -> data[i];
		H -> data[i] = H -> data[i / 2];
		H -> data[i / 2] = temp;
		i /= 2;
	}
	return 1;
}

void pop(Heap H) {
	H->data[1] = H->data[H->size];
	H->size--;
	heapify(H,1);
}

void destroyHeap(Heap H) {
	if(H != NULL) {
		free(H->data);
		free(H);
	}
}

int main()
{
  return 0;
}