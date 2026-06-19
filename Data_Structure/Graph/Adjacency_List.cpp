/*
  数据结构 作业08 图 邻接表 （2025.5.25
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

Graph createGraph() {
  Graph g = (Graph)malloc(sizeof(AdjGraph));
  g->vertexNum = 0;
  g->edgeNum = 0;
  return g;
}

int locateVertex(Graph g, VertexType v) {
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->vexs[i].data == v) return i;
  }
  return -1;
}

void addVertex(Graph g, VertexType v) {
  if(locateVertex(g,v) != -1) return;
  g->vexs[g->vertexNum].data = v;
  g->vexs[g->vertexNum].visited = 0;
  g->vexs[g->vertexNum].firstEdge = NULL;
  g->vertexNum++;
}

ENode* findEdge(Graph g,int i,int j) {
  ENode* p = g->vexs[i].firstEdge;
  while(p != NULL) {
    if(p->adjVertex == j) return p;
    p = p->nextEdge;
  }
  return NULL;
}

void addEdge(Graph g, VertexType v1, VertexType v2, int w) {
  int x = locateVertex(g,v1);
  int y = locateVertex(g,v2);
  if(x == -1 || y == -1 || x == y) return;
  ENode* p = findEdge(g,x,y);
  if(p != NULL) {
    if(p->weight > w) {
      ENode* t = findEdge(g,y,x);
      p->weight = w;
      t->weight = w;
    }
  }
  else {
    p = (ENode*)malloc(sizeof(ENode));
    p->weight = w;
    p->adjVertex = y;
    p->nextEdge = g->vexs[x].firstEdge;
    g->vexs[x].firstEdge = p;

    ENode* t = (ENode*)malloc(sizeof(ENode));
    t->weight = w;
    t->adjVertex = x;
    t->nextEdge = g->vexs[y].firstEdge;
    g->vexs[y].firstEdge = t;
    g->edgeNum++;
  }
}

void delEdge(Graph g,VertexType x,VertexType y) {
  int i = locateVertex(g,x);
  int j = locateVertex(g,y);
  if(i == -1 || j == -1) return;
  ENode* p = g->vexs[i].firstEdge, *pre = NULL;
  while(p != NULL && p->adjVertex != j) {
    pre = p;
    p = p->nextEdge;
  }
  if(p == NULL) return;
  if(pre == NULL) {
    g->vexs[i].firstEdge = p->nextEdge;
  }
  else {
    pre->nextEdge = p->nextEdge;
  }
  free(p);
  ENode* t = g->vexs[j].firstEdge, *pre2 = NULL;
  while(t != NULL && t->adjVertex != i) {
    pre2 = t;
    t = t->nextEdge;
  }
  if(t == NULL) return;
  if(pre2 == NULL) {
    g->vexs[j].firstEdge = t->nextEdge;
  }
  else {
    pre2->nextEdge = t->nextEdge;
  }
  free(t);
  g->edgeNum--;
}

void delVertex(Graph g, VertexType v) {
  int i = locateVertex(g,v);
  if(i == -1) return;
  ENode* p = g->vexs[i].firstEdge;
  while(p != NULL) {
    delEdge(g,v,g->vexs[p->adjVertex].data);
    p = g->vexs[i].firstEdge;
  }
  g->vexs[i].firstEdge = NULL;
  g->vexs[i] = g->vexs[g->vertexNum - 1];
  if(i != g->vertexNum - 1) {
    for(int j = 0;j < g->vertexNum - 1; ++j) {
      ENode* cur = g->vexs[j].firstEdge;
      while(cur != NULL) {
        if(cur->adjVertex == g->vertexNum - 1) {
          cur->adjVertex = i;
        }
        cur = cur->nextEdge;
      }
    }
  }
  g->vertexNum--;
}

void DFS(Graph g, int i) {
  if(g == NULL || i < 0 || i >= g->vertexNum) return;
  g->vexs[i].visited = 1;
  ENode* p = g->vexs[i].firstEdge;
  while(p != NULL) {
    if(g->vexs[p->adjVertex].visited != 1) {
      DFS(g,p->adjVertex);
    }
    p = p->nextEdge;
  }
}

void BFS(Graph g,int i) {
  g->vexs[i].visited = 1;
  queue<int> q;
  q.push(i);
  while(!q.empty()) {
    int cur = q.front();
    q.pop();
    ENode* p = g->vexs[cur].firstEdge;
    while(p != NULL) {
      if(g->vexs[p->adjVertex].visited != 1) {
        g->vexs[p->adjVertex].visited = 1;
        q.push(p->adjVertex);
      }
      p = p->nextEdge;
    }
  }
}

int connect(Graph g, VertexType x, VertexType y) {
  int i = locateVertex(g,x);
  int j = locateVertex(g,y);
  if(i == -1 || j == -1) return 0;
  DFS(g,i);
  if(g->vexs[j].visited == 1) return 1;
  return 0;
}

int connectedComps(Graph g) {
  if(g == NULL || g->vertexNum == 0) return 0;
  int num = 0;
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->vexs[i].visited == 0) {
      num++;
      DFS(g,i);
    }
  }
  return num;
}

void destroyGraph(Graph g) {
  for(int i = 0;i < g->vertexNum; ++i) {
    ENode* p = g->vexs[i].firstEdge;
    while(p != NULL) {
      ENode* temp = p;
      p = p->nextEdge;
      free(temp);
    }
    g->vexs[i].firstEdge = NULL;
  }
  free(g);
}

int main()
{
  Graph g = createGraph();
  for(int i = 0;i < 6; ++i) {
    addVertex(g,(char)65 + i);
  }
  addEdge(g,'A','B',2);
  addEdge(g,'C','D',5);
  cout << locateVertex(g,'D') << '\n';
  cout << locateVertex(g,'Z') << '\n';
  cout << "---------\n";
  ENode* p = NULL;
  if(p = findEdge(g,2,3), p != NULL) cout << p->adjVertex << '\n';
  if(p = findEdge(g,1,3), p == NULL) cout << "B,D无边\n";
  cout << "---------\n";
  delEdge(g,'C','D');
  if(p = findEdge(g,2,3), p == NULL) cout << "C,D无边,删除成功\n";
  cout << "---------\n";
  delVertex(g,'B');
  cout << locateVertex(g,'B') << '\n';
  if(p = findEdge(g,1,3), p == NULL) cout << "B,D无边\n";
  return 0;
}