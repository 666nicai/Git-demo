/*# B 图深度优先遍历

## 题目描述

编写程序对给定的有向图(不一定连通)进行深度优先遍历,图中包含 n 个顶点,
编号为 0 至 n-1。本题限定在深度优先遍历过程中,如果同时出现多个待访问的顶点,
则优先选择编号最小的一个进行访问,以顶点 0 为遍历起点。

## 输入格式

输入第一行为两个整数 n 和 e,分别表示图的顶点数和边数,其中 n 不超过 20000,
e 不超过 50。接下来 e 行表示每条边的信息,每行为两个整数 a、b,表示该边的
端点编号,但各边并非按端点编号顺序排列。

## 输出格式

输出为一行整数,每个整数后一个空格,即该有向图的深度优先遍历结点序列。
*/
#include<bits/stdc++.h>
using namespace std;

vector<int> g[20005];           // 邻接表
bool vis[20005];

void dfs(int u){
    vis[u]=true;
    printf("%d ",u);            // 题面要求每个整数后跟一个空格
    for(int v:g[u])
        if(!vis[v]) dfs(v);
}

int main(){
    int n,e;
    scanf("%d%d",&n,&e);
    for(int i=0;i<e;i++){
        int a,b;
        scanf("%d%d",&a,&b);
        g[a].push_back(b);
    }
    for(int i=0;i<n;i++)
        sort(g[i].begin(),g[i].end());      // 邻接点升序,保证先访问编号小的
    for(int i=0;i<n;i++)
        if(!vis[i]) dfs(i);                 // 不连通:每个未访问点再起搜
    printf("\n");
    return 0;
}
