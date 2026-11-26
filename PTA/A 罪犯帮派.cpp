/*# A 罪犯帮派

## 题目描述

Tabu 市的警察局决定结束混乱,因此要采取行动根除城市中的几大帮派。目前的问题是,
给出两个罪犯,他们是属于同一帮派么?城市里一共有多少个帮派?假设在 Tabu 市现有
n 名罪犯,编号为 1 到 n。给出 m 条消息表示属于同一帮派的两个罪犯编号。
请基于这些不完全的信息帮助警方计算出他们想要的信息。

## 输入格式

输入第一行为三个正整数,n、m 和 q。n 为罪犯数;m 为给出的已知信息数量;q 为查询数。
接下来 m 行,每行 2 个正整数 a 和 b,表示罪犯 a 和罪犯 b 属于同一帮派。
接下来 q 行,每行 2 个正整数 c 和 d,即查询罪犯 c 和 d 是否属于同一帮派。
每行输入的整数以空格间隔,n、m、q 均不超过 1000。

## 输出格式

输出为 q+1 行,前 q 行对应于输入的 q 个查询的结果,如果属于同一帮派,
则输出 "In the same gang.",否则输出 "In different gangs."。
最后一行为一个整数,表示帮派数目。

## 输入样例

3 2 1
1 2
2 3
1 3

## 输出样例

In the same gang.
1
*/
#include<bits/stdc++.h>
using namespace std;

int par[1005];

int find(int x){                // 路径压缩:一路挂到根上
    return par[x]==x?x:par[x]=find(par[x]);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m,q;
    cin>>n>>m>>q;
    for(int i=1;i<=n;i++) par[i]=i;     // 起初每人自成一派
    while(m--){                         // 合并同一帮派的两人
        int a,b; cin>>a>>b;
        int ra=find(a),rb=find(b);
        if(ra!=rb) par[ra]=rb;
    }
    while(q--){                         // 查询:根相同即同派
        int c,d; cin>>c>>d;
        cout<<(find(c)==find(d)?"In the same gang.":"In different gangs.")<<"\n";
    }
    int cnt=0;                          // 根结点的个数就是帮派数
    for(int i=1;i<=n;i++)
        if(find(i)==i) cnt++;
    cout<<cnt<<"\n";
    return 0;
}
