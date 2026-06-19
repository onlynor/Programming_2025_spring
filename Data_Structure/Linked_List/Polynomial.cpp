/*
  数据结构作业 作业01 线性表 单链表->多项式 (2025.3.4
*/
#include<bits/stdc++.h>

using namespace std;

typedef struct Node
{
    int  coef;	
    int  exp;	
    struct Node *next;
} PolyNode, *PolyList;

PolyList createList() {
  PolyList head = (PolyList)malloc(sizeof(PolyNode));
  head -> next = NULL;
  return head;
}

void insertTail(PolyList L, int coef, int exp) {
  PolyList p = L;
  while(p -> next != NULL) {
    p = p -> next;
  }
  PolyList q = (PolyList)malloc(sizeof(PolyNode));
  q -> coef = coef;
  q -> exp = exp;
  p -> next = q;
  q -> next = NULL;
}
//输出
void printList(PolyList L) {
  PolyList p = L -> next;
  if(p == NULL) {
    cout << "0" << '\n';
    return;
  }
  if(p -> exp == 0) {
    cout << p -> coef << '\n';
    return;
  }
  int cnt = 0;
  while(p != NULL) {
     if(p -> coef > 0 && cnt != 0) cout << '+';

     if(p -> coef == -1 && p -> exp != 0) cout << '-';
     else if(abs(p -> coef) == 1 && p -> exp == 0) cout << p -> coef;

     if(abs(p -> coef) != 1) cout << p -> coef;
         
     if(p -> exp != 0 && p -> exp != 1) {
      cout << "x^";
      cout << p -> exp;
     }
     else if(p -> exp == 1) cout << 'x';
     cnt++;
     p = p -> next;
  }
  cout << '\n';
}
//求导
void derivative(PolyList L) {
  PolyList p = L -> next;
  PolyList t = L;
  if(p == NULL) return;
  while(p != NULL) {
    if(p -> exp > 0) {
      p -> coef *= p -> exp;
      p -> exp --;
      t = p;
    }
    else if(p -> exp == 0) {
      t -> next = p -> next;
      free(p);
      p = t -> next;
      continue;
    }
    p = p -> next;
  }
}
//相加
void polyAdd(PolyList LA, PolyList LB,PolyList LC) {
  PolyList i = LA -> next;
  PolyList j = LB -> next;
  while(i != NULL && j != NULL) {
    PolyList p = LC;
    while(p -> next != NULL) {
      p = p -> next;
    }
    PolyList q = (PolyList)malloc(sizeof(PolyNode));
    if(i -> exp > j -> exp) {
      q -> coef = i -> coef;
      q -> exp = i -> exp;
      i = i -> next;
    }
    else if(i -> exp < j -> exp) {
      q -> coef = j -> coef;
      q -> exp = j -> exp;
      j = j -> next;
    }
    else {
        q -> coef = i -> coef + j -> coef;
        q -> exp = i -> exp;
        i = i -> next;
        j = j -> next;
        if(q -> coef == 0) {
          free(q);
          continue;
        }
    }
    p -> next = q;
    q -> next = NULL;
  }
  while(i != NULL) {
    PolyList p = LC;
    while(p -> next != NULL) {
      p = p -> next;
    }
    PolyList q = (PolyList)malloc(sizeof(PolyNode));
    q -> coef = i -> coef;
    q -> exp = i -> exp;
    i = i -> next;
    p -> next = q;
    q -> next = NULL;
  }
  while(j != NULL) {
    PolyList p = LC;
    while(p -> next != NULL) {
      p = p -> next;
    }
    PolyList q = (PolyList)malloc(sizeof(PolyNode));
    q -> coef = j -> coef;
    q -> exp = j -> exp;
    j = j -> next;
    p -> next = q;
    q -> next = NULL;
  }
}
//相减
void polySub(PolyList LA, PolyList LB,PolyList LC) {
  PolyList i = LA -> next;
  PolyList j = LB -> next;
  while(i != NULL && j != NULL) {
    PolyList p = LC;
    while(p -> next != NULL) {
      p = p -> next;
    }
    PolyList q = (PolyList)malloc(sizeof(PolyNode));
    if(i -> exp > j -> exp) {
      q -> coef = i -> coef;
      q -> exp = i -> exp;
      i = i -> next;
    }
    else if(i -> exp < j -> exp) {
      q -> coef = -j -> coef;
      q -> exp = j -> exp;
      j = j -> next;
    }
    else {
        q -> coef = i -> coef - j -> coef;
        q -> exp = i -> exp;
        i = i -> next;
        j = j -> next;
        if(q -> coef == 0) {
          free(q);
          continue;
        }
    }
    p -> next = q;
    q -> next = NULL;
  }
  while(i != NULL) {
    PolyList p = LC;
    while(p -> next != NULL) {
      p = p -> next;
    }
    PolyList q = (PolyList)malloc(sizeof(PolyNode));
    q -> coef = i -> coef;
    q -> exp = i -> exp;
    i = i -> next;
    p -> next = q;
    q -> next = NULL;
  }
  while(j != NULL) {
    PolyList p = LC;
    while(p -> next != NULL) {
      p = p -> next;
    }
    PolyList q = (PolyList)malloc(sizeof(PolyNode));
    q -> coef = -j -> coef;
    q -> exp = j -> exp;
    j = j -> next;
    p -> next = q;
    q -> next = NULL;
  }
}

int main()
{
  PolyList LA = createList();
  PolyList LB = createList();
  PolyList LC = createList();
  
  insertTail(LA,2,5);
  insertTail(LA,1,3);
  insertTail(LA,3,1);
  insertTail(LA,1,0);

  insertTail(LB,3,4);
  insertTail(LB,5,2);
  insertTail(LB,5,1);
  insertTail(LB,1,0);

  printList(LA);
  printList(LB);

  polySub(LA,LB,LC);
  printList(LC);
  
  return 0;
}