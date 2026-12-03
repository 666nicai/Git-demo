/*# C 排列论文

## 题目描述

给定编号为 1 至 n 的 n 篇论文,以及 m 个形如 d,u (1<=d,u<=n,d!=u) 的引用关系,
表示论文论文 d 中定义的一个名词在论文 u 中被引用。现在要对这 n 篇论文重新排列,
排列方案须满足如下要求: 一篇论文引用的名词必须排在他全面论文中被定义过。
请编写程序粗略计算都有多少种满足要求的方案,如果无满足要求的方案则输出 0,
如果有唯一方案则输出 1,如果有多方案则输出 2。

## 输入格式

输入包含多组数据,每组数据第一行为两个正整数 n 和 m,分别表示论文篇数和引用
关系数,均不超过 100。接下来 m 行表示论文引用关系,每行为空格间隔的 2 个正整数
d 和 u,表示论文论文 d 中定义的一个名词在论文 u 中被引用。

## 输出格式

对于每组数据输出一个整数: 无满足要求的排列方案则输出 0,如果有唯一方案则输出
1,如果有多方案则输出 2。
*/
#include<bits/stdc++.h>
using namespace std;

int main(){
    int n,m;
    while(scanf("%d%d",&n,&m)==2){          // 多组数据,读到文件尾
        vector<vector<int>> g(n+1);
        vector<int> deg(n+1,0);
        for(int i=0;i<m;i++){
            int d,u;
            scanf("%d%d",&d,&u);
            g[d].push_back(u);              // d 必须先于 u:d -> u
            deg[u]++;
        }
        queue<int> q;
        for(int i=1;i<=n;i++)
            if(deg[i]==0) q.push(i);
        int done=0;
        bool multi=false;
        while(!q.empty()){
            if(q.size()>1) multi=true;      // 同一时刻多个可选:排列不唯一
            int u=q.front(); q.pop();
            done++;
            for(int v:g[u])
                if(--deg[v]==0) q.push(v);
        }
        if(done<n) printf("0\n");           // 有环:无合法排列
        else if(multi) printf("2\n");
        else printf("1\n");
    }
    return 0;
}
