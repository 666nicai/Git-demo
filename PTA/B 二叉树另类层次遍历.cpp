/*# B 二叉树另类层次遍历

## 题目描述

二叉树的 "S 型层次遍历" 定义为：从根结点开始，先自右向左遍历，然后下一层自左向右遍历，
再下一层自右向左遍历，以此类推。给定一棵非空二叉树，结点数据域为互不相等且不等于 0 的正整数，
请编写程序输出其 S 型层次遍历序列。

## 输入格式

输入为 1 组用空格间隔的正整数，表示带空指针信息的二叉树先根序列，其中空指针用 0 表示。
二叉树结点个数不超过 150000，高度不超过 5000。

## 输出格式

输出为一行整数，每个整数后一个空格，表示该二叉树的 S 型层次遍历序列。

## 输入样例

1 2 4 0 0 0 3 5 7 0 0 8 0 0 6 0 0

## 输出样例

1 2 3 6 5 4 7 8
*/
#include<bits/stdc++.h>
using namespace std;

struct Node{
    int v;                      // 数据域
    Node *l,*r;                 // 左右孩子
    Node(int v):v(v),l(nullptr),r(nullptr){}
};

Node* build(){                  // 按带空指针的先序序列建树
    int x;
    if(!(cin>>x)) return nullptr;   // 输入结束
    if(x==0) return nullptr;        // 0 表示空指针,递归终点
    Node *p=new Node(x);
    p->l=build();                   // 紧接着的一段是左子树
    p->r=build();                   // 再紧接着的一段是右子树
    return p;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Node *root=build();
    vector<Node*> cur,nxt;      // 当前层、下一层的结点
    cur.push_back(root);
    for(int dep=0;!cur.empty();dep++){
        if(dep&1)                                        // 奇数层:自左向右
            for(Node *p:cur) cout<<p->v<<" ";
        else                                             // 偶数层(含根的第 0 层):自右向左
            for(int i=cur.size()-1;i>=0;i--) cout<<cur[i]->v<<" ";
        nxt.clear();
        for(Node *p:cur){                                // 下一层统一按左->右排队
            if(p->l) nxt.push_back(p->l);
            if(p->r) nxt.push_back(p->r);
        }
        cur.swap(nxt);
    }
    cout<<"\n";
    return 0;
}
