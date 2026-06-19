/*
  数据结构 图 最短路径 Floyd算法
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

void Floyd(Graph g, int D[][MAXVEX], int P[][MAXVEX]) {
  for(int i = 0; i < g->vertexNum; ++i) {
    for(int j = 0; j < g->vertexNum; ++j) {
      if(i == j) {
        D[i][j] = 0;
        P[i][j] = i;
      }
      else if(g->edge[i][j] != INT_MAX) {
        D[i][j] = g->edge[i][j];
        P[i][j] = i;
      }
      else {
        D[i][j] = INT_MAX;
        P[i][j] = -1;
      }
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