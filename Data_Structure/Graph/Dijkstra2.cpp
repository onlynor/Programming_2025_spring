/*
  数据结构 图 最短路径 Dijkstra算法
*/
#include<bits/stdc++.h>
using namespace std;

#define MAXVEX 200 //最大顶点数
typedef char VertexType;

typedef struct ENode
{
  int adjVertex;  //该边所指的顶点编号
  int weight;     //边权
  struct ENode *nextEdge;  //下一条边
} ENode;

typedef struct VNode
{
  VertexType data;   //顶点信息
  int visited; //遍历标记. 1:已遍历  0:未遍历
  ENode *firstEdge; //第一条出边
} VNode;

typedef struct
{
  VNode vexs[MAXVEX];
  int vertexNum,edgeNum; //点数和边数
}AdjGraph,*Graph;

int findMin(Graph g, int D[], int final[]) {
  int k = -1;
  int mi = INT_MAX;
  for(int i = 0; i < g->vertexNum; ++i) {
    if(!final[i] && D[i] < mi) {
      mi = D[i];
      k = i;
    }
  }
  return k;
}

void Dijkstra(Graph g, int s, int D[], int P[]) {
  int final[MAXVEX] = {0};
  for(int i = 0; i < g->vertexNum; ++i) {
    D[i] = INT_MAX;
    P[i] = -1;
  }
  D[s] = 0;
  P[s] = s;  
  while(1) {
    int u = findMin(g, D, final);
    if(u == -1) return;     
    final[u] = 1; 
    ENode* p = g->vexs[u].firstEdge;
    while(p) {
      int v = p->adjVertex;
      if(!final[v] && D[u] != INT_MAX && p->weight != INT_MAX) {
        if(D[v] > D[u] + p->weight) {
          D[v] = D[u] + p->weight;
          P[v] = u;
        }
      }
      p = p->nextEdge;
    }
  }
}

int main()
{
  return 0;
}