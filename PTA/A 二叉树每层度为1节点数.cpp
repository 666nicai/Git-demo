/*# A 二叉树每层度为 1 结点数

## 题目描述

编写程序统计一棵非空二叉树中每层度为 1 的结点的数目，二叉树结点个数不超过 100。

## 输入格式

输入为一个字符串，表示带空指针信息的二叉树先根序列。其中空指针信息用 # 表示，
二叉树结点为 a-z, A-Z 的字母。

## 输出格式

输出为若干行，按层数从小到大次序输出二叉树每层度为 1 的结点个数，
即第 1 行输出第 0 层度为 1 的结点个数，第 2 行输出第 1 层度为 1 的结点个数，以此类推。

## 输入样例

ABD###CE###

## 输出样例

0
2
0
*/
#include<bits/stdc++.h>
using namespace std;

struct Node{
    char v;                     // 数据域:a-z, A-Z
    int l,r;                    // 左右孩子的下标,-1 表示空
} t[205];

int tot;

int build(const string &s,int &i){  // i 是当前扫描位置
    if(i>=(int)s.size()||s[i]=='#'){ i++; return -1; }   // 空指针,吃掉这个 '#'
    int id=++tot;
    t[id].v=s[i++];                     // 根
    t[id].l=build(s,i);                 // 紧接着是左子树
    t[id].r=build(s,i);                 // 再紧接着是右子树
    return id;
}

int main(){
    string s; cin>>s;
    int i=0;
    int root=build(s,i);
    vector<int> cur,nxt;            // 当前层、下一层的结点下标
    cur.push_back(root);
    while(!cur.empty()){
        int c=0;                    // 本层度为 1 的结点数
        nxt.clear();
        for(int id:cur){
            int d=(t[id].l!=-1)+(t[id].r!=-1);  // 孩子个数就是度
            if(d==1) c++;
            if(t[id].l!=-1) nxt.push_back(t[id].l);   // 下一层仍按左->右排
            if(t[id].r!=-1) nxt.push_back(t[id].r);
        }
        cout<<c<<"\n";
        cur.swap(nxt);
    }
    return 0;
}
