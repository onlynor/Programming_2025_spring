/*
  数据结构 最小生成树 Prim算法
*/
#include<bits/stdc++.h>
using namespace std;

#define MAXVEX 1000 //最大顶点数
typedef char VertexType;

typedef struct ENode
{
  int adjVertex;  //该边所指的顶点编号
  int weight;     //边权
  struct ENode *nextEdge;  //下一条边
}ENode;

typedef struct VNode
{
  VertexType data;   //顶点信息
  ENode *firstEdge; //第一条出边
} VNode;

typedef struct
{
  VNode vexs[MAXVEX];
  int vertexNum,edgeNum; //点数和边数
}AdjGraph,*Graph;

int locateVertex(Graph g, VertexType v) {
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->vexs[i].data == v) return i;
  }
  return -1;
}

int findMin(int d[],int n) {
  int k = -1, mi = INT_MAX;
  for(int i = 0;i < n; ++i) {
    if(d[i] < mi && d[i] > 0) {
      k = i;
      mi = d[i];
    }
  }
  return k;
}

void addVertex(Graph g, VertexType v); 
void addEdge(Graph g, VertexType v1, VertexType v2, int w); 

int Prim(Graph g, VertexType u,Graph t) {
  int parent[MAXVEX], d[MAXVEX];
  int weightSum = 0, k = locateVertex(g,u);
  if(k == -1) return -1;
  int n = g->vertexNum;
  for(int i = 0;i < n; ++i) d[i] = INT_MAX;
  addVertex(t,u);
  d[k] = 0;
  parent[k] = -1;
  ENode* p = g->vexs[k].firstEdge;
  while(p) {
    int i = p->adjVertex;
    if(p->weight < d[i]) {
      d[i] = p->weight;
      parent[i] = k;
    }
    p = p->nextEdge;
  }
  for(int i = 1;i < n; ++i) {
    k = findMin(d,n);
    if(k == -1) return -1;
    addVertex(t,g->vexs[k].data);
    addEdge(t,g->vexs[k].data,g->vexs[parent[k]].data,d[k]);
    weightSum += d[k];
    d[k] = 0;
    ENode* q = g->vexs[k].firstEdge;
    while(q) {
      int j = q->adjVertex;
      if(d[j] != 0 && d[j] > q->weight) {
        d[j] = q->weight;
        parent[j] = k;
      }
      q = q->nextEdge;
    }
  }
  return weightSum;
}

int main()
{
    
  return 0;
}