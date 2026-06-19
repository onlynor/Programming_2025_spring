/*
  数据结构 最小生成树 Kruskal算法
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

int Kruskal(Graph g) {
	int count = 0, weightSum = 0;
	struct Edge {
		int begin, end, weight;
	};
	struct Edge edges[MAXVEX * MAXVEX];
	int parent[MAXVEX]; 
	int k = 0;
	for(int i = 0;i < g->vertexNum; ++i) {
		for(int j = 0;j < i; ++j) {
			if(g->edge[i][j] != INT_MAX && g->edge[i][j] > 0) {
				edges[k].begin = i;
				edges[k].end = j;
				edges[k].weight = g->edge[i][j];
				k++;
			}
		}
	}
	//边数组权值排序 
	for(int i = 0;i < k; ++i) {
		int mi = i;
		for(int j = i + 1;j < k; ++j) {
			if(edges[j].weight < edges[mi].weight) mi = j;
		}
		if(mi != i) {
			struct Edge t = edges[mi];
			edges[mi] = edges[i];
			edges[i] = t;
		}
	}
	
	for(int i = 0;i < g->vertexNum; ++i) parent[i] = -1;
	for(int i = 0;i < k; ++i) {
		int x1 = edges[i].begin, x2 = edges[i].end;
		int n, m;
		while(parent[x1] != -1) {
			x1 = parent[x1];
		}
		n = x1;
		while(parent[x2] != -1) {
			x2 = parent[x2];
		}
		m = x2;
		if(n != m) {
			parent[n] = m;
			weightSum += edges[i].weight;
			count++;
			if(count == g->vertexNum - 1) {
				return weightSum;
			} 
		}
	}
	return -1;
}

int main()
{
  return 0;
}