/*# D ab间路径

## 题目描述

给定一棵非空二叉树，结点数据域值为互不相等且不等于 0 的正整数，同时给定两个正整数 a 和 b，
请编写程序输出数据域值为 a 和 b 的两个结点间的路径和路径长度。路径不受父子关系约束，
只要两个结点间有边，就算路径。路径长度按边数计。

## 输入格式

输入第一行为一组用空格间隔的整数，表示带空指针信息的二叉树先根序列（空指针用 0 表示），
二叉树结点个数不超过 150000，高度不超过 5000。第二行为一个整数 T，表示查询数目。
接下来 T 行，每行两个互不相等的正整数 a 和 b，保证 a 和 b 一定在二叉树中。

## 输出格式

对于每个查询输出为两行整数。第一行为 1 个整数，表示两个结点间的路径长度；
第二行为 1 行整数，每个整数后一个空格，表示路径。

## 输入样例

1 2 9 0 0 0 3 5 7 0 0 8 0 0 6 0 0
3
7 8
6 8
9 8

## 输出样例

2
7 5 8
3
6 3 5 8
5
9 2 1 3 5 8
*/
#include<bits/stdc++.h>
using namespace std;

struct Node{
    int v;                      // 数据域
    int l,r;                    // 左右孩子下标,-1 表示空
    int par,dep;                // 父结点下标(根为 0)、深度(根为 0)
} t[150005];

int tot;

int build(int par,int dep){     // 顺带记下父结点和深度,后面查路径全靠这两样
    int x;
    if(!(cin>>x)) return -1;    // 输入结束
    if(x==0) return -1;         // 0 表示空指针
    int id=++tot;
    t[id].v=x; t[id].par=par; t[id].dep=dep;
    t[id].l=build(id,dep+1);    // 左子树
    t[id].r=build(id,dep+1);    // 右子树
    return id;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    build(0,0);
    unordered_map<int,int> pos;     // 值 -> 结点下标,建完树后再填
    pos.reserve(tot*2);
    for(int i=1;i<=tot;i++) pos[t[i].v]=i;

    int T; cin>>T;
    vector<int> up,dn;              // a->LCA 一侧、b->LCA 一侧(不含 LCA)
    while(T--){
        int a,b; cin>>a>>b;
        int u=pos[a],v=pos[b];
        while(t[u].dep>t[v].dep) u=t[u].par;    // 深的先往上爬,直到同一层
        while(t[v].dep>t[u].dep) v=t[v].par;
        while(u!=v){ u=t[u].par; v=t[v].par; }  // 再一起往上爬,相遇处即 LCA
        int lca=u;
        up.clear();
        for(int x=pos[a];x!=lca;x=t[x].par) up.push_back(t[x].v);
        up.push_back(t[lca].v);                 // a 一侧含 LCA
        dn.clear();
        for(int x=pos[b];x!=lca;x=t[x].par) dn.push_back(t[x].v);  // b 一侧不含,免得重复
        cout<<up.size()-1+dn.size()<<"\n";      // 边数 = 结点数 - 1
        for(int x:up) cout<<x<<" ";
        for(int i=dn.size()-1;i>=0;i--) cout<<dn[i]<<" ";  // b 一侧倒过来才是 LCA->b 的顺序
        cout<<"\n";
    }
    return 0;
}
