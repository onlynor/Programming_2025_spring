/*
  数据结构 最小生成树 Kruskal算法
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
    ENode *firstEdge; //第一条出边
} VNode;

typedef struct
{
    VNode vexs[MAXVEX];
    int vertexNum,edgeNum; //点数和边数
}AdjGraph,*Graph;


int Kruskal(Graph g) {
	int count = 0, weightSum = 0;
	struct Edge {
		int begin, end, weight;
	};
	struct Edge edges[MAXVEX * MAXVEX];
	int parent[MAXVEX]; 
	int k = 0;
	for(int i = 0;i < g->vertexNum; ++i) {
		ENode* p = g->vexs[i].firstEdge;
		while(p != NULL) {
			if(i < p->adjVertex) {
				edges[k].begin = i;
				edges[k].end = p->adjVertex;
				edges[k].weight = p->weight;
				k++;
			}
			p = p->nextEdge;
		}
	}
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

int Kruskal2(Graph g, Graph t) {
	int count = 0, weightSum = 0;
	struct Edge {
		int begin, end, weight;
	};
	struct Edge edges[MAXVEX * MAXVEX];
	int parent[MAXVEX]; 
	int k = 0;
	for(int i = 0;i < g->vertexNum; ++i) {
		addVertex(t,g->vexs[i].data);
		ENode* p = g->vexs[i].firstEdge;
		while(p != NULL) {
			if(i < p->adjVertex) {
				edges[k].begin = i;
				edges[k].end = p->adjVertex;
				edges[k].weight = p->weight;
				k++;
			}
			p = p->nextEdge;
		}
	}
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
			addEdge(t,g->vexs[x1].data,g->vexs[x2].data,edges[i].weight);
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
void addVertex(Graph g, VertexType v); 
void addEdge(Graph g, VertexType v1, VertexType v2, int w); 