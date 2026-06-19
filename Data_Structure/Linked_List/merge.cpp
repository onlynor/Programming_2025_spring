/*
  数据结构 链表应用 链表合并
*/
#include<bits/stdc++.h>
using namespace std;

typedef struct Node
{
  int  coef;	//系数(coefficient)
  int  exp;	//指数(exponent)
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

void printList(PolyList L) {
  PolyList p = L -> next;
  if(p == NULL) {
    cout << "0" << endl;
    return;
  }
  if(p -> exp == 0) {
    cout << p -> coef << endl;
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
  cout << endl;
}

void polyAdd(PolyList LA, PolyList LB,PolyList LC) {
  PolyList i = LA->next, j = LB->next;
  PolyList tail = LC, p = NULL;
  while(i != NULL && j != NULL) {
    p = (PolyList)malloc(sizeof(PolyNode));
    if(i->exp > j->exp) {
      p->coef = i->coef;
      p->exp = i->exp;
      i = i->next;
    }
    else if(i->exp == j->exp) {
      p->coef = i->coef + j->coef;
      p->exp = i->exp;
      i = i->next;
      j = j->next;
      if(p->coef == 0) {
        free(p);
        continue;
      }
    }
    else {
      p->coef = j->coef;
      p->exp = j->exp;
      j = j->next;
    }
    p->next = NULL;
    tail->next = p;
    tail = p;
  }
  if(i != NULL) {
    tail->next = i;
  }
  if(j != NULL) {
    tail->next = j;
  }
}

int main()
{
  PolyList LA = createList();
  PolyList LB = createList();
  PolyList LC = createList();
  
  insertTail(LA,3,5);
  insertTail(LA,1,3);
  insertTail(LA,3,1);
  // insertTail(LA,1,0);

  insertTail(LB,-3,5);
  insertTail(LB,5,2);
  insertTail(LB,5,1);
  insertTail(LB,1,0);

  printList(LA);
  printList(LB);

  polyAdd(LA,LB,LC);
  printList(LC);
  return 0;
}