/*
  数据结构 作业07 树 并查集 （2025.5.25
*/
#include<bits/stdc++.h>
using namespace std;

typedef int ElementType;
typedef struct
{
  int * parent;
  int size;
  int * rank; //按秩合并
}SNode,* Set;

Set createSet(int size) {
  Set s = (Set)malloc(sizeof(SNode));
  s->parent = (ElementType*)malloc(sizeof(int) * size);
  s->size = size;
  s->rank = (ElementType*)malloc(sizeof(int) * size);
  return s;
}

void initSet(Set S) {
  for(int i = 0;i < S->size; ++i) {
    S->parent[i] = -1;
    S->rank[i] = 0;
  }
}

// int findSet(Set S,int x) {
//   if(S->parent[x] != -1) {
//     S->parent[x] = findSet(S,S->parent[x]); 
//     return S->parent[x];
//   }
//   return x;
// }

int findSet(Set S,int x) {
  int rt = x;
  while(S->parent[rt] != -1) {
    rt = S->parent[rt];
  }
  while(x != rt) {
    int parent = S->parent[x];
    S->parent[x] = rt;
    x = parent;
  }
  return rt;
}

void unionSet(Set S,int x,int y) {
  int root_a = findSet(S,x);
  int root_b = findSet(S,y);
  if(root_a == root_b) return;
  if(S->rank[root_a] > S->rank[root_b]) {
    S->parent[root_b] = root_a;
  }
  else if(S->rank[root_a] < S->rank[root_b]) {
    S->parent[root_a] = root_b; 
  }
  else {
    S->parent[root_a] = root_b;
    S->rank[root_b] += 1;
  }
}

int main()
{
  int n, m, k;
  scanf("%d%d",&n,&m);
  Set s = createSet(n);
  initSet(s);
  while(m --) {
    int x, y;
    scanf("%d %d",&x,&y);
    unionSet(s,x,y);
  }
  scanf("%d",&k);
  while(k --) {
    int a, b;
    scanf("%d %d",&a,&b);
    if(findSet(s,a) == findSet(s,b)) printf("yes\n");
    else printf("no\n");
  }
  return 0;
}