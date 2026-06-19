/*
  数据结构 二叉搜索树 查找操作
*/
#include<bits/stdc++.h>

using namespace std;

const int N = 2e6;

int main() {
  char s[N];
  scanf("%s",s);
  set<int> bst;
  for(int i = 0; s[i] != '\0';) {
    if(isdigit(s[i])) {
      int val = 0;
      while(s[i] != '\0' && isdigit(s[i])) {
        val = val * 10 + (s[i] - '0');
        i++;
      }
      bst.insert(val);
    }
    else i++;
  }
  int T;
  scanf("%d",&T);
  while(T --) {
    int x;
    scanf("%d",&x);
    printf((bst.count(x)) ? "yes\n" : "no\n");
  }
  return 0;
}