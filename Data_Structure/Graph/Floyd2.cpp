/*
  数据结构 图 最短路径 Floyd算法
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

void Floyd(Graph g, int D[][MAXVEX], int P[][MAXVEX]) {
  for(int i = 0;i < g->vertexNum; ++i) {
    for(int j = 0;j < g->vertexNum; ++j) {
      D[i][j] = (i == j) ? 0 : INT_MAX;
      P[i][j] = (i == j) ? i : -1;
    }
  }
  for(int i = 0;i < g->vertexNum; ++i) {
    ENode* p = g->vexs[i].firstEdge;
    while(p) {
      int j = p->adjVertex;
      D[i][j] = p->weight;
      P[i][j] = i;
      p = p->nextEdge;
    }
  }
  for(int k = 0; k < g->vertexNum; ++k) {
    for(int i = 0; i < g->vertexNum; ++i) {
      if(D[i][k] == INT_MAX) continue;
      for(int j = 0; j < g->vertexNum; ++j) {
        if(D[k][j] == INT_MAX) continue;
        if(D[i][j] > D[i][k] + D[k][j]) {
          D[i][j] = D[i][k] + D[k][j];
          P[i][j] = P[k][j];
        }
      }
    }
  }
}

int main()
{
  return 0;
}