/*
  数据结构 图 AOE网络
*/
#include<bits/stdc++.h>
using namespace std;

#define MAXVEX 100 /*最大顶点数*/
typedef char VertexType;

struct AOENetworkStruct;
typedef struct AOENetworkStruct *AOENetwork;

typedef struct ENode
{
    int adjVertex;  //边的终点编号
    int weight;     //边权
    int earliest;   //活动最早开始时间
    int latest;     //活动最晚开始时间
    struct ENode *nextEdge;  //下一条边
} ENode;

typedef struct VNode
{
    VertexType data;    //顶点信息/
    int inDegree;       //入度/
    int earliest;       //事件最早发生时间/
    int latest;         //事件最晚发生时间
    ENode *firstEdge; //第一条出边
} VNode;

struct AOENetworkStruct
{
    VNode vexs[MAXVEX];    //点表
    int vertexNum, edgeNum; //顶点数和弧数
};

AOENetwork createGraph() {
  AOENetwork net = (AOENetwork)malloc(sizeof(AOENetworkStruct));
  net->vertexNum = 0;
  net->edgeNum = 0;
  return net;
}

int locateVertex(AOENetwork g, VertexType v) {
  int k = -1;
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->vexs[i].data == v) k = i;
  }
  return k;
}

void addVertex(AOENetwork g, VertexType v) {
  if(locateVertex(g,v) != -1) return;
  g->vexs[g->vertexNum].data = v;
  g->vertexNum++;
}

ENode* findEdge(AOENetwork g, int i, int j) {
  ENode* p = g->vexs[i].firstEdge;
  while(p) {
    if(p->adjVertex == j) return p;
    p = p->nextEdge;
  }
  return NULL;
}

void addEdge(AOENetwork g, VertexType v1, VertexType v2, int w) {
  int i = locateVertex(g,v1);
  int j = locateVertex(g,v2);
  if(i == -1 || j == -1 || i == j) return;
  ENode* p = findEdge(g,i,j);
  if(p != NULL) {
    if(p->weight > w) {
      p->weight = w;
    }
  }
  else if(p == NULL) {
    p = (ENode*)malloc(sizeof(ENode));
    p->adjVertex = j;
    p->weight = w;
    p->nextEdge = g->vexs[i].firstEdge;
    g->vexs[i].firstEdge = p;
    g->vexs[p->adjVertex].inDegree++;
    g->edgeNum++;
  }
}

int TopSort(AOENetwork g,stack<int> &out) {
	stack<int> in;
	int cnt = 0,x,y;
	for(int i = 0;i < g->vertexNum; ++i) {
		g->vexs[i].earliest = 0;
		if(g->vexs[i].inDegree == 0) in.push(i); 
	}
	while(!in.empty()) {
		x = in.top();
		out.push(x);
		in.pop();
		cnt++;
		ENode* p = g->vexs[x].firstEdge;
		while(p) {
			y = p->adjVertex;
			g->vexs[y].inDegree--;
			if(g->vexs[y].inDegree == 0) in.push(y);
			g->vexs[y].earliest = max(g->vexs[y].earliest,g->vexs[x].earliest + p->weight);
			p = p->nextEdge;
		}
	}
	if(cnt < g->vertexNum) return 0;
	return 1;
}

void event(AOENetwork g) {
	int x,y;
	stack<int> out;
	if(!TopSort(g,out)) return;
	for(int i = 0;i < g->vertexNum; ++i) {
		g->vexs[i].latest = g->vexs[g->vertexNum - 1].earliest;
	} 
	while(!out.empty()) {
		x = out.top();
		out.pop();
		ENode* p = g->vexs[x].firstEdge;
		while(p) {
			y = p->adjVertex;
			g->vexs[x].latest = min(g->vexs[x].latest,g->vexs[y].latest - p->weight);
			p = p->nextEdge;
		}
	}
}

int active(AOENetwork g) {
	int cnt = 0;
	for(int x = 0;x < g->vertexNum; ++x) {
		ENode*p = g->vexs[x].firstEdge;
		while(p) {
			int y = p->adjVertex;
			p->earliest = g->vexs[x].earliest;
			p->latest = g->vexs[y].latest - p->weight;
			if(p->earliest == p->latest) cnt++;
			p = p->nextEdge;
		}
	}
	return cnt;
}

int DFS(AOENetwork g,int x) {
	if(x == g->vertexNum - 1) return 1;
	ENode* p = g->vexs[x].firstEdge;
	int cnt = 0;
	while(p != NULL) {
		if(p->earliest == p->latest) {
			cnt += DFS(g,p->adjVertex);
		}
		p = p->nextEdge;
	}
	return cnt;
}

int pathNum(AOENetwork g) {
	return DFS(g,0); 
}

int main()
{
	AOENetwork g = createGraph();
  int n;
  cin >> n;
  char c;
  while(n--) {
    cin >> c;
    addVertex(g,c);
	}
	char v,u;
	while(1) {
		cin >> v >> u;
		int w;
		if(v == '0' && u == '0') break;
		cin >> w;
		addEdge(g,v,u,w);
	}
	event(g);
  active(g);
	printf("%d\n",pathNum(g));
  return 0;
}