/*# D 哈夫曼编码

## 题目描述

编写程序,根据给定的字符及频率生成哈夫曼编码,计算最优总编码长度,并对给定的 01 串
进行解码。

为保证哈夫曼树的唯一性,构建哈夫曼树及编码时须遵循以下规则:
(1) 结点大小比较规则:权值较小的结点较小;若权值相同,则以该结点为根的子树中,
    包含的最小字符较小的结点较小。
(2) 合并规则:合并两个根结点时,较小的结点必须作为左孩子。
(3) 编码规则:生成哈夫曼编码时,左分支标记为 0,右分支标记为 1。

## 输入格式

第一行为一个整数 n,表示字符集中有 n 种字符,n 不超过 50。
接下来 n 行,每行包含一个字符和一个正整数(权值),字符限定为大小写英文字母。
最后一行是一个由 0 和 1 组成的字符串,表示待解码的哈夫曼编码。

## 输出格式

输出共 n+2 行:
第 1 行输出一个整数,表示最优总编码长度。
接下来 n 行,按各字符的输入顺序输出其哈夫曼编码,格式为"字符:编码"。
最后 1 行输出一个字符串,表示解码结果(假定待解码的编码一定合法)。
*/
#include<bits/stdc++.h>
using namespace std;

int w[105],lc[105],rc[105];     // 结点池:权值、左右孩子(-1 为空)
char mn[105];                   // 子树内最小字符
int cnt;

struct Cmp{                     // 小顶堆:权值小者优先,同权按最小字符
    bool operator()(int a,int b) const{
        if(w[a]!=w[b]) return w[a]>w[b];
        return mn[a]>mn[b];
    }
};

priority_queue<int,vector<int>,Cmp> pq;
map<char,string> code;

void gen(int u,string s,long long &total){
    if(lc[u]==-1){              // 叶子:编码确定,累加 权值×码长
        code[mn[u]]=s;
        total+=(long long)w[u]*s.size();
        return;
    }
    gen(lc[u],s+"0",total);
    gen(rc[u],s+"1",total);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin>>n;
    vector<char> ch(n);
    for(int i=0;i<n;i++){
        int x;
        cin>>ch[i]>>x;
        w[++cnt]=x; mn[cnt]=ch[i];
        lc[cnt]=rc[cnt]=-1;
        pq.push(cnt);
    }
    while(pq.size()>1){         // 每次取最小的两个结点合并
        int a=pq.top(); pq.pop();
        int b=pq.top(); pq.pop();
        int u=++cnt;
        w[u]=w[a]+w[b];
        mn[u]=min(mn[a],mn[b]);
        lc[u]=a; rc[u]=b;       // 较小的 a 作左孩子
        pq.push(u);
    }
    int root=pq.top();
    long long total=0;
    gen(root,"",total);
    cout<<total<<"\n";
    for(int i=0;i<n;i++)
        cout<<ch[i]<<":"<<code[ch[i]]<<"\n";
    string s; cin>>s;
    string res;
    int u=root;
    for(char c:s){              // 从根沿 0/1 走,到叶子输出一个字符
        u=(c=='0')?lc[u]:rc[u];
        if(lc[u]==-1){
            res+=mn[u];
            u=root;
        }
    }
    cout<<res<<"\n";
    return 0;
}
