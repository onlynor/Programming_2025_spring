/*
  数据结构 哈希表 链地址法
*/
#include <bits/stdc++.h>
using namespace std;

typedef int ElementType;

typedef struct HashNode
{
  ElementType key;
  struct HashNode * next;
}HashNode,* List;

typedef struct
{
  int size;
  List * lists;//槽指针,所有链表均有头结点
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

HashTable * create(int size) {
  HashTable* h = (HashTable*)malloc(sizeof(HashTable));
  h->size = nextPrime(size);
  h->lists = (List*)malloc(sizeof(List) * h->size);
  for(int i = 0;i < h->size; ++i) {
    List p = (List)malloc(sizeof(HashNode));
    p->next = NULL;
    h->lists[i] = p;
  }
  return h;
}

int hash1(HashTable * h,ElementType key) {
  return (key + 1) % h->size; 
}

HashNode * find(HashTable * h,ElementType key) {
  int k = hash1(h,key);
  List p = h->lists[k]->next;
  while(p) {
    if(p->key == key) return p;
      p = p->next;
  }
  return NULL;
}

void insert(HashTable * h,ElementType key)  {
  if(find(h,key)) return;
  int k = hash1(h,key);
  List p = h->lists[k];
  List t = (List)malloc(sizeof(HashNode));
  t->key = key;
  t->next = p->next;
  p->next = t;
}

HashNode * findPre(HashTable * h,ElementType key) {
  int k = hash1(h,key);
  List p = h->lists[k];
  while(p->next) {
    if(p->next->key == key) return p; 
    p = p->next;
  }
  return NULL;
}

void del(HashTable * h,ElementType key) {
  List pre = findPre(h,key);
  if(!pre) return;
  List t = pre->next;
  pre->next = t->next;
  free(t);
}

void destroy(HashTable * h) {
  for(int i = 0;i < h->size; ++i) {
    List p = h->lists[i];
    while(p) {
      List t = p;
      p = p->next;
      free(t);
    }
  }
  free(h->lists);
  free(h);
}

int main()
{
  return 0;
}