/*# C 二叉树和等于某值路径

## 题目描述

已知二叉树结点为不等于 0 的整数。给定一个整数 K，请编写程序找出以根结点为起点、
叶结点为终点的所有路径中，结点值之和等于 K 的所有路径。若没有满足条件的路径，则亦能识别。

## 输入格式

输入为 2 行，第一行为一组用空格间隔的整数，个数不超过 100，表示带空指针信息的二叉树
先根序列，其中空指针信息用 0 表示。第 2 行为整数 K。

## 输出格式

输出第一行为一个整数，表示满足条件的路径条数；若没有则输出 0。
从第二行开始，每行为一条满足条件的路径；若有多条，则按从左到右的次序依次输出，
路径中每个结点值后一个空格。若两条不同的路径包含的各结点值恰好相等，则都需输出。

## 输入样例

8 5 1 0 0 2 0 0 7 0 0
15

## 输出样例

2
8 5 2
8 7
*/
#include<bits/stdc++.h>
using namespace std;

struct Node{
    int v;                      // 数据域,允许负数
    Node *l,*r;                 // 左右孩子
    Node(int v):v(v),l(nullptr),r(nullptr){}
};

Node* build(){                  // 按带空指针的先序序列建树
    int x;
    if(!(cin>>x)) return nullptr;   // 输入结束
    if(x==0) return nullptr;        // 0 表示空指针,递归终点
    Node *p=new Node(x);
    p->l=build();
    p->r=build();
    return p;
}

long long K;                        // 和可能超出 int,用 long long
vector<int> path;                   // 当前正在走的根->叶路径
vector<vector<int>> res;            // 所有满足条件的路径

void dfs(Node *p,long long sum){
    if(!p) return;
    path.push_back(p->v);
    sum+=p->v;
    if(!p->l&&!p->r&&sum==K)        // 必须是叶子,区间和才对应一条根->叶路径
        res.push_back(path);
    dfs(p->l,sum);
    dfs(p->r,sum);
    path.pop_back();                // 回溯:离开这个结点时把它从路径里摘掉
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Node *root=build();
    cin>>K;
    dfs(root,0);                    // 先左后右,天然就是"从左到右"的次序
    cout<<res.size()<<"\n";
    for(auto &pa:res){
        for(int x:pa) cout<<x<<" ";
        cout<<"\n";
    }
    return 0;
}
