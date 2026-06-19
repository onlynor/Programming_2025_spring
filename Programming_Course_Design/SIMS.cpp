/* SIMS - ACM-style student information management system */
#include <bits/stdc++.h>

using namespace std;

typedef struct {
  string id, name;
  char sex;
  double a, b, c;
} Data;

typedef struct Node {
  Data data;
  Node* next;
} Node;

Node* tail = NULL;  // Tail pointer for tail insertion

Node* create() {
  Node* head = new Node;
  head->next = NULL;
  tail = head;
  return head;
}

void read(Data* p) {
  cin >> p->id >> p->name >> p->sex >> p->a >> p->b >> p->c;
}

void write(Data* p) {
  cout << p->id << ' ' << p->name << ' ' << p->sex << ' ';
  cout << setprecision(1) << fixed << p->a << ' ' << p->b << ' ' << p->c
       << '\n';
}

void insert(Node* L) {
  cout << "Insert:\n";
  Node* p = new Node;
  read(&(p->data));
  Node* q = L->next;
  while (q != NULL) {
    if (q->data.id == p->data.id) {
      cout << "Failed\n";
      delete p;
      return;
    }
    q = q->next;
  }
  p->next = tail->next;
  tail->next = p;
  tail = p;
  write(&(p->data));
}

void List(Node* L) {
  cout << "List:\n";
  Node* p = L->next;
  while (p != NULL) {
    write(&(p->data));
    p = p->next;
  }
}

void Lsort(Node* L) {
  Node* i = L->next;
  if (i == NULL || i->next == NULL) return;
  for (; i->next != NULL; i = i->next) {
    for (Node* j = i->next; j != NULL; j = j->next) {
      if (j->data.id < i->data.id) {
        Data q = j->data;
        j->data = i->data;
        i->data = q;
      }
    }
  }
}

void find(Node* L, string idd) {
  cout << "Find:\n";
  Node* p = L->next;
  while (p != NULL) {
    if (p->data.id == idd) {
      write(&(p->data));
      return;
    }
    p = p->next;
  }
  cout << "Failed\n";
}

void change(Node* L) {
  cout << "Change:\n";
  Node* q = new Node;
  read(&(q->data));
  Node* p = L->next;
  while (p != NULL) {
    if (p->data.id == q->data.id) {
      write(&(q->data));
      p->data.name = q->data.name;
      p->data.sex = q->data.sex;
      p->data.a = q->data.a;
      p->data.b = q->data.b;
      p->data.c = q->data.c;
      free(q);
      return;
    }
    p = p->next;
  }
  cout << "Failed\n";
  free(q);
}

void Delete(Node* L, string qid) {
  cout << "Delete:\n";
  Node* p = L;
  while (p->next != NULL) {
    if (p->next->data.id == qid) {
      cout << "Deleted\n";
      Node* q = p->next;
      p->next = q->next;
      delete q;
      return;
    }
    p = p->next;
  }
  cout << "Failed\n";
}

void Quit(Node* L) {
  cout << "Good bye!\n";
  Node* p = L->next;
  while (p != NULL) {
    Node* q = p;
    p = p->next;
    delete q;
  }
  delete L;
  exit(0);
}

int main() {
  Node* L = create();
  string cmd;
  while (1) {
    cin >> cmd;
    if (cmd == "Insert")
      insert(L);
    else if (cmd == "Quit" || cmd == "Exit")
      Quit(L);
    else if (cmd == "List") {
      Lsort(L);
      List(L);
    } else if (cmd == "Find") {
      string idd;
      cin >> idd;
      find(L, idd);
    } else if (cmd == "Change")
      change(L);
    else if (cmd == "Delete") {
      string qid;
      cin >> qid;
      Delete(L, qid);
    }
  }
  return 0;
}