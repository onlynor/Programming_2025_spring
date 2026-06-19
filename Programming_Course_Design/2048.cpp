/* 2048 - ACM-style 2048 tile-merging simulation */
#include <bits/stdc++.h>

using namespace std;

int mp[4][4];
int t[4][4];  // Used to determine whether the matrix has changed
int score = 0;
void init(int x, int y) { mp[x][y] = 2; }

void show() {
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (j > 0) cout << ' ';
      cout << mp[i][j];
    }
    cout << '\n';
  }
  cout << score << '\n';
}
// 0 -> A , 1 -> S , 2 -> D , 3 -> W
void turn(int count) {
  if (count == 0) return;
  while (count--) {
    int temp[4][4];
    for (int i = 0; i < 4; ++i) {
      for (int j = 0; j < 4; ++j) {
        temp[j][3 - i] = mp[i][j];
      }
    }
    memcpy(mp, temp, sizeof temp);
  }
}

void left() {
  for (int i = 0; i < 4; ++i) {
    int k = 0;
    for (int j = 0; j < 4; ++j) {
      if (mp[i][j] != 0) {
        if (j != k) {
          mp[i][k] = mp[i][j];
          mp[i][j] = 0;
        }
        k++;
      }
    }
  }
}

bool isChanged() {
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (t[i][j] != mp[i][j]) return true;
    }
  }
  return false;
}

void move(char dir) {
  memcpy(t, mp, sizeof mp);
  int count = 0, cnt = 0;
  switch (dir) {
    case 'A':
      count = 0;
      cnt = 0;
      break;
    case 'S':
      count = 1;
      cnt = 3;
      break;
    case 'D':
      count = 2;
      cnt = 2;
      break;
    case 'W':
      count = 3;
      cnt = 1;
      break;
  }
  turn(count);
  left();
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 3; ++j) {
      if (mp[i][j] != 0 && mp[i][j] == mp[i][j + 1]) {
        mp[i][j] *= 2;
        score += mp[i][j];
        mp[i][j + 1] = 0;
      }
    }
  }
  left();
  turn(cnt);
  if (isChanged()) {
    int x, y;
    while (cin >> x >> y) {
      if (mp[x][y] == 0) {
        init(x, y);
        return;
      }
    }
  }
}

bool over() {
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      if (mp[i][j] == 0) return false;
    }
  }
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 3; ++j) {
      if (mp[i][j] == mp[i][j + 1]) return false;
    }
  }
  for (int j = 0; j < 4; ++j) {
    for (int i = 0; i < 3; ++i) {
      if (mp[i][j] == mp[i + 1][j]) return false;
    }
  }
  return true;
}

int main() {
  int T = 2;
  while (T--) {
    int x, y;
    cin >> x >> y;
    init(x, y);
  }
  while (1) {
    char cmd;
    cin >> cmd;
    if (cmd == '@') break;
    cout << cmd << '\n';
    move(cmd);
    show();
    if (over()) {
      cout << "Game Over\n";
      break;
    }
  }
  return 0;
}
