/*
  数据结构 实验09 图 邻接矩阵 （2025.5.18
*/
#include<bits/stdc++.h>
using namespace std;

#define MAXVEX 100
typedef char VertexType;
typedef int EdgeType;
typedef struct {
  VertexType vexs[MAXVEX]; //顶点表
  EdgeType edge[MAXVEX][MAXVEX]; //邻接矩阵,即边表
  int visited[MAXVEX];
  int vertexNum,edgeNum;
}MGraph,*Graph;

Graph createGraph() {
  Graph G = (MGraph*)malloc(sizeof(MGraph));
  G->vertexNum = 0;
  G->edgeNum = 0;
  return G;
}

int locateVertex(Graph g,VertexType v) {
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->vexs[i] == v) return i;
  }
  return -1;
}

void addVertex(Graph g,VertexType v) {
  int k = locateVertex(g,v);
  if(k == -1) {
    g->vexs[g->vertexNum] = v;
    g->vertexNum++;
    for(int i = 0;i < g->vertexNum; ++i) {
      g->edge[i][k] = 0;
      g->edge[k][i] = 0;
    }
  }
}

void addEdge(Graph g, VertexType x, VertexType y) {
  int lox = locateVertex(g,x);
  int loy = locateVertex(g,y);
  if(lox == -1 || loy == -1 || g->edge[lox][loy] == 1 || g->edge[loy][lox] == 1) return;
  g->edge[lox][loy] = 1;
  g->edge[loy][lox] = 1;
  g->edgeNum++;
}

void delEdge(Graph g,VertexType x,VertexType y) {
  int lox = locateVertex(g,x);
  int loy = locateVertex(g,y);
  if(lox == -1 || loy == -1 || g->edge[lox][loy] == 0 || g->edge[loy][lox] == 0) return;
  g->edge[lox][loy] = 0;
  g->edge[loy][lox] = 0;
  g->edgeNum--;
}

void destroyGraph(Graph g) {
  if(g != NULL) free(g);
}

void delVertex(Graph g,VertexType v) {
  int k = locateVertex(g,v);
  if(k == -1) return;
  g->vexs[k] = g->vexs[g->vertexNum - 1];
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->edge[i][k] == 1) g->edgeNum--; 
    g->edge[i][k] = g->edge[i][g->vertexNum - 1];
  }
  for(int i = 0;i < g->vertexNum; ++i) {
    g->edge[k][i] = g->edge[g->vertexNum - 1][i];
  }
  g->vertexNum--;
}

int degree(Graph g,VertexType v) {
  int lov;
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->vexs[i] == v) lov = i;
  }
  int ans = 0;
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->edge[i][lov] == 1) ans++;
  }
  return ans;
}

void DFS(Graph g, int i) {
  g->visited[i] = 1;
  for(int j = 0;j < g->vertexNum; ++j) {
    if(g->visited[j] == 0 && g->edge[i][j] == 1) 
      DFS(g,j);
  }
}

void BFS(Graph g, int i) {
  g->visited[i] = 1;
  queue<int> q;
  q.push(i);
  while(!q.empty()) {
    int v = q.front();
    q.pop();
    for(int j = 0;j < g->vertexNum; ++j) {
      if(g->visited[j] == 0 && g->edge[v][j] == 1) {
        q.push(j);
        g->visited[j] = 1;
      }
    }
  }
}

int connect(Graph g, VertexType v, VertexType u) {
  int lov = -1, lou = -1;
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->vexs[i] == v) {
      lov = i;
      break;
    }
  }
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->vexs[i] == u) {
      lou = i;
      break;
    }
  }
  if(lov != -1 && lou != -1) {
    g->visited[lov] = 1;
    queue<int> q;
    q.push(lov);
    while(!q.empty()) {
      int pos = q.front();
      q.pop();
      if(pos == lou) return 1;
      for(int j = 0;j < g->vertexNum; ++j) {
        if(g->visited[j] == 0 && g->edge[pos][j] == 1) {
          q.push(j);
          g->visited[j] = 1;
        }
      }
    }     
  }
  return 0;
}

int connectedComps(Graph g) {
  if(g == NULL || g->vertexNum == 0) return 0;
  int num = 0;
  for(int i = 0;i < g->vertexNum; ++i) {
    if(g->visited[i] == 0) {
      num ++;
      DFS(g,i);
    }
  }
  return num;
}

int distance(Graph g,VertexType v, VertexType u) {
  int lou = locateVertex(g,u);
  int lov = locateVertex(g,v);
  if(lou != -1 && lov != -1) {
    // for(int i = 0;i < g->vertexNum; ++i) g->visited[i] = 0;
    memset(g->visited,0,sizeof(g->visited));
    vector<int> dis(g->vertexNum,-1);
    queue<int> q;
    g->visited[lov] = 1;
    q.push(lov);
    dis[lov] = 0;
    while(!q.empty()) {
      int cur = q.front();
      q.pop();
      if(lou == cur) return dis[cur];
      for(int i = 0;i < g->vertexNum; ++i) {
        if(g->edge[cur][i] == 1 && g->visited[i] == 0) {
          g->visited[i] = 1;
          dis[i] = dis[cur] + 1;
          q.push(i);
        }
      }
    }
  }
  return 0;
}

int main()
{
  Graph g = createGraph();
  for(int i = 0;i < MAXVEX; ++i) {
    for(int j = 0;j < MAXVEX; ++j) {
      g->edge[i][j] = 0;
    }
  }
  addVertex(g,'A');
  addVertex(g,'B');
  addEdge(g,'A','B');
  addVertex(g,'C');
  addVertex(g,'D');
  addEdge(g,'B','D');
  cout << "这是点\n";
  for(int i = 0;i < g->vertexNum; ++i) cout << g->vexs[i];
  cout << '\n';
  cout << "这是边\n";
  for(int i = 0;i < g->vertexNum; ++i) {
    for(int j = 0;j < g->vertexNum; ++j) {
      cout << g->edge[i][j] << ' ';
    }
    cout << '\n';
  }
  cout << distance(g,'A','D');
  return 0;
}