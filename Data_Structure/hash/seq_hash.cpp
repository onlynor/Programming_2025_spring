/*
  数据结构 哈希表 开放定址法
*/
#include <bits/stdc++.h>
using namespace std;

#define USED 1
#define EMPTY 0

typedef int ElementType;

typedef struct
{
  ElementType key; //关键数字
  int flag;        //状态标志：USED(槽已用)或EMPTY(空闲)
}Cell;

typedef struct
{
  Cell *cells;  //散列表槽指针
  int capacity; //散列表容量
  int size;     //散列表大小
}HashTable;

bool prime(int n) {
  if(n == 1 || n % 2 == 0) return false;
  if(n == 2) return true;
  for(int i = 3;i <= n / i; ++i) {
    if(n % i == 0) return false;
  }
  return true;
}

int nextPrime(int n) {
  if(n == 2) return 3;
  if(n % 2 == 0) n++;
  while(!prime(n)) {
    n += 2;
  }
  return n;
}

int hash1(HashTable * h,ElementType key) {
	return (key + 1) % h->capacity;
}

int find(HashTable * h,ElementType key) {
	int k = hash1(h,key);
	int i = 2;
	while(h->cells[k].flag) {
		if(h->cells[k].key == key) return k;
		k = (key + i * i) % h->capacity;
		i++;
		if(i > h->capacity) return -1;
	}
	h->cells[k].key = key;
	return k;
}

void insert(HashTable * h,ElementType key) {
	int pos = find(h,key);
	if(h->cells[pos].flag) return;
	h->cells[pos].key = key;
	h->cells[pos].flag = 1;
}

void rehash(HashTable * h) {
	HashTable* rh = (HashTable*)malloc(sizeof(HashTable));
	rh->capacity = nextPrime(h->capacity * 2);
	rh->size = 0;
	rh->cells = (Cell*)malloc(sizeof(Cell) * rh->capacity);
	for(int i = 0;i < h->capacity; ++i) {
		if(h->cells[i].flag) {
			insert(rh,h->cells[i].key);
		}
	}
  free(h->cells);
  h->capacity = rh->capacity;
  h->size = rh->size;
  h->cells = rh->cells;
  free(rh);
}

void insert(HashTable * h,ElementType key) {
  int pos = find(h,key);
  if(h->cells[pos].flag) return;
  double judge = 1.0 * h->size / h->capacity;
  if(judge > 0.5) {
    rehash(h);
    pos = find(h,key);
  }
  h->cells[pos].key = key;
  h->cells[pos].flag = 1;
  h->size++;
}

int main()
{
  
  return 0;
}