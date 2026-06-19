/* PushBox - ACM-style Sokoban simulation */
#include <bits/stdc++.h>

using namespace std;

int n, m;
bool trap = false;
typedef struct point {
  int x, y;
} po;

char mp[35][35];
po p;
vector<po> tar, box;

bool over(int x, int y) {
  return mp[x][y] == '#' || x < 0 || x >= n || y < 0 || y >= m;
}

bool isBox(int x, int y) {
  for (int i = 0; i < box.size(); ++i) {
    if (x == box[i].x && y == box[i].y) return true;
  }
  return false;
}

bool isTar(int x, int y) {
  for (int i = 0; i < tar.size(); ++i) {
    if (x == tar[i].x && y == tar[i].y) return true;
  }
  return false;
}

bool victory() {
  for (int i = 0; i < box.size(); ++i) {
    if (!isTar(box[i].x, box[i].y)) return false;
  }
  return true;
}

bool Trap(int x, int y) { return mp[x][y] == 'X'; }

void move(char dir) {
  int dx = 0, dy = 0;
  switch (dir) {
    case 'A':
      dy--;
      break;
    case 'D':
      dy++;
      break;
    case 'W':
      dx--;
      break;
    case 'S':
      dx++;
      break;
  }
  int nx = p.x + dx, ny = p.y + dy;
  if (over(nx, ny)) return;
  for (int i = 0; i < box.size(); ++i) {
    if (box[i].x == nx && box[i].y == ny) {
      int rx = nx + dx, ry = ny + dy;
      if (over(rx, ry) || isBox(rx, ry)) return;
      box[i] = {rx, ry};
      break;
    }
  }
  p.x = nx;
  p.y = ny;
}

void show() {
  char t[35][35];
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      t[i][j] = (mp[i][j] == '#') ? '#' : '.';
      if (mp[i][j] == 'X') t[i][j] = 'X';
    }
  }
  for (int i = 0; i < tar.size(); ++i) {
    t[tar[i].x][tar[i].y] = 'T';
  }
  for (int i = 0; i < box.size(); ++i) {
    t[box[i].x][box[i].y] = (isTar(box[i].x, box[i].y)) ? 'O' : 'B';
    if (Trap(box[i].x, box[i].y)) {
      t[box[i].x][box[i].y] = '*';
      trap = true;
      break;
    }
  }
  t[p.x][p.y] = (isTar(p.x, p.y)) ? '@' : 'P';
  if (Trap(p.x, p.y)) {
    t[p.x][p.y] = '!';
    trap = true;
  }
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      cout << t[i][j];
    }
    cout << '\n';
  }
}

int main() {
  cin >> n >> m;
  for (int i = 0; i < n; ++i) {
    cin >> mp[i];
    for (int j = 0; j < m; ++j) {
      switch (mp[i][j]) {
        case 'P':
          p = {i, j};
          break;
        case 'B':
          box.push_back({i, j});
          break;
        case 'T':
          tar.push_back({i, j});
          break;
        case 'O':
          box.push_back({i, j});
          tar.push_back({i, j});
          break;
        case '@':
          p = {i, j};
          tar.push_back({i, j});
          break;
      }
    }
  }
  string s;
  cin >> s;
  for (int i = 0; i < s.size(); ++i) {
    cout << s[i] << '\n';
    move(s[i]);
    show();
    if (trap) {
      cout << "Trapped\n";
      break;
    }
    if (victory()) {
      cout << "Victory!\n";
      break;
    }
  }
  return 0;
}