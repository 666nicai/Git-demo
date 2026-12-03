/*# A 图的创建

## 题目描述

请编写程序创建一个有向图。有向图中包含 n 个顶点,编号为 0 至 n-1。

## 输入格式

输入第一行为两个正整数 n 和 e,分别表示图的顶点数和边数,其中 n 不超过 20000,
e 不超过 20000。接下来 e 行表示每条边的信息,每行为 3 个非负整数 a、b、c,
其中 a 和 b 表示该边的端点编号,c 表示权值。各边并非按端点编号顺序排列。

## 输出格式

按顶点编号递增顺序输出每个顶点引出的边,每个顶点占一行,若某顶点没有引出边,
则不输出。每行表示一个顶点引出的所有边,格式为 a:(a,b,w),......,表示有向边
a->b 的权值为 w,a 引出的多条边按编号 b 的递增排列。
*/
#include<bits/stdc++.h>
using namespace std;

struct Edge{
    int b,w;                    // 终点、权值
};

vector<Edge> g[20005];          // 邻接表,只存引出边

int main(){
    int n,e;
    scanf("%d%d",&n,&e);
    for(int i=0;i<e;i++){
        int a,b,c;
        scanf("%d%d%d",&a,&b,&c);
        g[a].push_back({b,c});
    }
    for(int u=0;u<n;u++){
        if(g[u].empty()) continue;          // 没有引出边则不输出
        sort(g[u].begin(),g[u].end(),       // 按终点编号升序
             [](const Edge&x,const Edge&y){return x.b<y.b;});
        printf("%d:",u);
        for(auto &ed:g[u])                  // 括号直接相连,无分隔符
            printf("(%d,%d,%d)",u,ed.b,ed.w);
        printf("\n");
    }
    return 0;
}
