/*
  数据结构 图 最短路径 Dijkstra算法
*/
#include<bits/stdc++.h>
using namespace std;

#define MAXVEX 100
typedef char VertexType;
typedef int EdgeType;
typedef struct
{
  VertexType vexs[MAXVEX]; //顶点表
  EdgeType edge[MAXVEX][MAXVEX]; //邻接矩阵,即边表
  int vertexNum,edgeNum;
} MGraph,*Graph;

int findMin(Graph g,int D[],int final[]) {
  int k = -1, mi = INT_MAX;
  for(int i = 0;i < g->vertexNum; ++i) {
    if(final[i] != 1 && mi > D[i]) {
      mi = D[i];
      k = i;
    }
  }
  return k;
}

void Dijkstra(Graph g, int s, int D[], int P[]) {
  int final[MAXVEX];
  memset(final,0,sizeof final);
  for(int i = 0;i < g->vertexNum; ++i) {
    D[i] = g->edge[s][i];
    P[i] = i;
    if(D[i] < INT_MAX) P[i] = s;
  }
  final[s] = 1;
  D[s] = 0;
  while(1) {
    int k = findMin(g,D,final);
    if(k == -1) return;
    final[k] = 1;
    for(int i = 0;i < g->vertexNum; ++i) {
      if(g->edge[k][i] == INT_MAX || final[i]) 
        continue;
      if(D[i] > D[k] + g->edge[k][i]) {
        D[i] = D[k] + g->edge[k][i];
        P[i] = k;
      }
    }
  }
}

int main()
{
   
  return 0;
}