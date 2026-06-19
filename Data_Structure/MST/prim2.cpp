/*
  数据结构 最小生成树 Prim算法
*/
#include<bits/stdc++.h>
using namespace std;


#define MAXVEX 100
typedef char VertexType;
typedef int EdgeType;
typedef struct {
  VertexType vexs[MAXVEX]; //顶点表
  EdgeType edge[MAXVEX][MAXVEX]; //邻接矩阵,即边表
  int vertexNum,edgeNum;
}MGraph,*Graph;

int locateVertex(Graph G, VertexType v);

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

int Prim(Graph g, VertexType u) {
  int weightSum = 0,k = locateVertex(g,u);
  if(k == -1) return -1;
  int d[MAXVEX];
  int n = g->vertexNum;
  for(int i = 0;i < n; ++i) {
    d[i] = g->edge[k][i];
  }
  d[k] = 0;
  for(int i = 1;i < n; ++i) {
    k = findMin(d,n);
    if(k == -1) return -1;
    weightSum += d[k];
    d[k] = 0;
    for(int j = 0;j < n; ++j) {
      if(d[j] && d[j] > g->edge[k][j]) {
        d[j] = g->edge[k][j];
      }
    }
  }
  return weightSum;
}

int main()
{
  
  return 0;
}