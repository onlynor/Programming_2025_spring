# DataStructure-spr2025

- 数据结构课程实验代码，采用 ACM 输入输出格式，面向千锤百炼OJ系统

## 项目结构

```
├── Linear/             # 线性结构
│   ├── seqList.cpp     # 顺序表
│   ├── List.cpp        # 单链表
│   ├── stack.cpp       # 顺序栈
│   ├── L_stack.cpp     # 链式栈
│   ├── queue.cpp       # 顺序队列
│   └── L_queue.cpp     # 链式队列
├── Linked_List/        # 链表应用
│   ├── Polynomial.cpp  # 多项式运算
│   └── merge.cpp       # 链表合并
├── BST/                # 二叉搜索树
│   ├── create.cpp      # 广义表形式创建
│   ├── insert.cpp      # 插入操作
│   ├── find.cpp        # 查找操作
│   └── judge.cpp       # 判断是否为BST
├── Graph/              # 图
│   ├── Adjacency_Matrix.cpp  # 邻接矩阵
│   ├── Adjacency_List.cpp    # 邻接表
│   ├── Dijkstra.cpp          # Dijkstra最短路径
│   ├── Dijkstra2.cpp         # Dijkstra最短路径
│   ├── Floyd.cpp             # Floyd最短路径
│   ├── Floyd2.cpp            # Floyd最短路径
│   ├── AOE.cpp               # AOE网关键路径
│   └── AOEnet.cpp            # AOE网络
├── MST/                # 最小生成树
│   ├── Kruskal.cpp     # Kruskal算法
│   ├── Kruskal1.cpp    # Kruskal算法
│   ├── prim.cpp        # Prim算法
│   └── prim2.cpp       # Prim算法
├── Huffman/            # 哈夫曼树
│   ├── Huffman.cpp     # 哈夫曼编码
│   ├── FuffmanEncode.cpp  # 编码与解码
│   └── Tree.cpp        # 遍历与操作
├── heap/               # 堆
│   └── heap.cpp        # 二叉堆与堆排序
├── hash/               # 哈希表
│   ├── seq_hash.cpp    # 开放定址法
│   └── link_hash.cpp   # 链地址法
└── Uset/               # 并查集
    └── union_find_set.cpp  # Union-Find
```

## 编译运行

每个 `.cpp` 文件独立编译运行：

```bash
g++ file.cpp -o file.exe
./file.exe < input.txt
```
