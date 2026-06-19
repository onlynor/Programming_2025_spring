/*
  数据结构 哈夫曼树 哈夫曼编码
*/
#include <bits/stdc++.h>
using namespace std;

typedef int KeyType;
typedef struct
{
    KeyType value;
    int weight;
} Node;

typedef struct HTNode
{
    KeyType value; //节点数值
    int weight;  //节点权
    HTNode * lchild;
    HTNode * rchild;
    int depth;
    bool operator < (const HTNode &a)const
    {
        return weight < a.weight||(weight==a.weight&&value < a.value);
    }
} HTNode, *HuffmanTree;

typedef HuffmanTree ElementType;
typedef struct
{
  ElementType * data; //数据
  int size;	 		//大小
  int capacity;  		//容量
} HNode, *Heap;

void swap(Heap H,int i,int smallest) {
	ElementType t = H->data[i];
	H->data[i] = H->data[smallest];
	H->data[smallest] = t;
}

Heap createHeap(int capacity) {
	HNode* H = (HNode*)malloc(sizeof(HNode));
	H->capacity = capacity;
	return H;
}

void heapify(Heap H,int i) {
	int l = 2 * i, r = l + 1, mi = i;
	if(l <= H -> size && *H -> data[l] < *H -> data[mi]) mi = l;
	if(r <= H -> size && *H -> data[r] < *H -> data[mi]) mi = r;
	if(mi != i) {
		swap(H,i,mi);
		heapify(H,mi);
	}
}

void initHeap(Heap H,Node data[],int n) {
	H -> data = (ElementType*)malloc((H -> capacity + 1) * sizeof (ElementType));
	for(int i = 1;i <= n; ++i) {
		ElementType p = (ElementType)malloc(sizeof (HTNode));
		p -> value = data[i].value;
		p -> weight = data[i].weight;
		p -> lchild = NULL;
		p -> rchild = NULL;
		p -> depth = 0;
		H -> data[i] = p;
	}
	H -> size = n;
	for(int i = H -> size / 2; i > 0; --i) {
		heapify(H,i);
	}
}

ElementType front(Heap H) {
	return H->data[1];
}

void push(Heap H,ElementType x) {
	if(H == NULL) return;
	if(H->capacity == H->size) return;
	H->size++;
	H->data[H->size] = x;
	for(int i = H->size;i > 1; i /= 2) {
		if(*(H->data[i]) < *(H->data[i / 2])) {
			swap(H,i,i / 2);
		}
	}
}

void pop(Heap H) {
	if(H->size == 1) {
		H->size--;
		return;
	}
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

HuffmanTree createHuffmanTree(Node data[],int n) {
	Heap H = createHeap(n);
	initHeap(H,data,n);
	while(H->size > 1) {
		HuffmanTree h = (HTNode*)malloc(sizeof(HTNode));
		ElementType left = front(H);
		pop(H);
		ElementType right = front(H);
		pop(H);
		h->depth = 0;
		h->weight = left->weight + right->weight;
		h->value = min(left->value,right->value);
		h->lchild = left->weight <= right->weight ? left : right;
		h->rchild = left->weight > right->weight ? left : right;
		push(H,h);
	}
	HuffmanTree root = front(H);
	destroyHeap(H);
	return root;
}

void huffmanCode(HuffmanTree HT,int code[],int depth) {
	if(HT->lchild == NULL && HT->rchild == NULL) {
		printf("%d:",HT->value);
		for(int i = 0;i < depth; ++i) printf("%d",code[i]);
		printf("\n");
	}
	if(HT->lchild != NULL) {
		code[depth] = 0;
		huffmanCode(HT->lchild,code,depth + 1);
	}
	if(HT->rchild != NULL) {
		code[depth] = 1;
		huffmanCode(HT->rchild,code,depth + 1);
	}
}

void initDepth(HuffmanTree HT,int depth) {
	if(HT != NULL) {
		HT->depth = depth;
		initDepth(HT->lchild,depth + 1);
		initDepth(HT->rchild,depth + 1);
	}
}

int getWPL(HuffmanTree HT) {
	if(HT == NULL) return 0;
	if(HT != NULL) {
		if(HT->lchild == NULL && HT->rchild == NULL) {
			return HT->depth * HT->weight; 
		}
		return getWPL(HT->lchild) + getWPL(HT->rchild);
	}
}
int main()
{
   
  return 0;
}