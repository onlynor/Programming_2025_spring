/* SnakeGame - ACM-style snake movement simulation */
#include <bits/stdc++.h>
using namespace std;

const int N = 210;

int n, m;
char a[25][25];
int foodx, foody;

typedef struct Snake {
  int headx, heady;
  int x[N], y[N];
  int length;
  char dir;
} Snake;

Snake snake;

void init() {
  snake.headx = n / 2;
  snake.heady = m / 2;
  snake.length = 3;
  snake.x[0] = snake.headx;
  snake.y[0] = snake.heady;
  snake.x[1] = snake.headx;
  snake.y[1] = snake.heady - 1;
  snake.x[2] = snake.headx;
  snake.y[2] = snake.heady - 2;
  snake.dir = '>';
}

void show() {
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      if (i == foodx && j == foody)
        a[i][j] = '@';
      else
        a[i][j] = '.';
    }
  }
  for (int i = 0; i < snake.length; ++i) {
    if (i == 0)
      a[snake.x[i]][snake.y[i]] = snake.dir;
    else
      a[snake.x[i]][snake.y[i]] = '*';
  }
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      cout << a[i][j];
    }
    cout << '\n';
  }
}
// Shift each body segment forward: tail takes the position of the segment ahead
void moveSnake() {
  for (int i = snake.length - 1; i > 0; --i) {
    snake.x[i] = snake.x[i - 1];
    snake.y[i] = snake.y[i - 1];
  }
  switch (snake.dir) {
    case '>':
      snake.heady++;
      break;
    case '^':
      snake.headx--;
      break;
    case '<':
      snake.heady--;
      break;
    case 'V':
      snake.headx++;
      break;
  }
  snake.x[0] = snake.headx;
  snake.y[0] = snake.heady;
}

void turnSnake(char direction) {
  switch (direction) {
    case 'W':
      snake.dir = '^';
      break;
    case 'D':
      snake.dir = '>';
      break;
    case 'A':
      snake.dir = '<';
      break;
    case 'S':
      snake.dir = 'V';
      break;
  }
}

bool isGameover() {
  for (int i = 0; i < snake.length; ++i) {
    if (snake.x[i] >= n || snake.y[i] >= m || snake.x[i] < 0 || snake.y[i] < 0)
      return true;
  }
  for (int i = 1; i < snake.length; ++i) {
    if (snake.x[i] == snake.headx && snake.y[i] == snake.heady) return true;
  }
  return false;
}

bool isTurn(char direction) {
  if (snake.dir == '>' && direction == 'A')
    return false;
  else if (snake.dir == '<' && direction == 'D')
    return false;
  else if (snake.dir == '^' && direction == 'S')
    return false;
  else if (snake.dir == 'V' && direction == 'W')
    return false;
  return true;
}

bool isneedFood(int a, int b) {
  for (int i = 0; i < snake.length; ++i) {
    if (snake.x[i] == a && snake.y[i] == b) return true;
  }
  return false;
}

void operate1(int step) {
  cout << step << '\n';
  for (int i = 0; i < step; ++i) {
    moveSnake();
    if (isGameover()) {
      cout << "Game Over!\n";
      exit(0);
    }
    if (isneedFood(foodx, foody)) {
      while (1) {
        cin >> foodx >> foody;
        if (!isneedFood(foodx, foody)) break;
      }
    }
  }
}

void operate2() {
  char direction;
  cin >> direction;
  cout << direction << '\n';
  if (isTurn(direction)) turnSnake(direction);
}

int main() {
  cin >> n >> m;
  cin >> foodx >> foody;
  init();
  int cnt = 1;
  while (1) {
    if (cnt % 2 != 0) {
      int step;
      cin >> step;
      if (step == -1) break;
      operate1(step);
    } else
      operate2();
    show();
    cnt++;
  }
  return 0;
}