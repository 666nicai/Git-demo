/*# B 衣服挂游戏

## 题目描述

有 n 个衣服挂,编号为 1 至 n,初始时按顺序挂在一个晾衣杆上,每个衣挂自成一列
(即相当于有 n 列,每列只含一个衣挂)。

爸爸让艾迪做如下操作 "x y",表示将衣挂 x 所在的列放在衣挂 y 所在的列下面,
即把 x 所在列的第一个衣挂,挂在 y 所在列的最下面的衣挂下面,
如果 x 和 y 已在同一列里,则忽略该操作。

爸爸给出一系列指令,请编写程序,输出艾迪完成爸爸的所有操作后,
每个衣挂所所在的列的第一个衣挂的编号。

## 输入格式

每个测试点包含多组测试数据,第一行 1 个整数 T,表示测试数据组数。
对于每组数据,第一行两个整数 n 和 m,分别表示衣挂个数和操作次数。
接下来 m 行,每行两个整数 x 和 y,表示爸爸让艾迪执行的一个操作。
T≤5, 1≤n, m≤30000, 1≤x, y≤n。

## 输出格式

输出为 T 行,每行为 n 个整数 a1 a2 ... an,每个整数后一个空格,
ai(1≤i≤n) 表示衣挂 i 所在列的第一个衣挂的编号。
*/
#include<bits/stdc++.h>
using namespace std;

namespace io{                       // 缓冲输入输出:本题时限很紧
    const int S=1<<16;
    char buf[S]; int p=0,l=0;
    inline int gc(){
        if(p==l){ l=(int)fread(buf,1,S,stdin); p=0; if(l==0) return -1; }
        return buf[p++];
    }
    inline int readInt(){           // 只读正整数,负数本题不会出现
        int c=gc();
        while(c!=-1&&(c<'0'||c>'9')) c=gc();
        int x=0;
        while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gc(); }
        return x;
    }
    char obuf[1<<22]; int op=0;
    inline void putInt(int x){
        char t[12]; int k=0;
        if(x==0) t[k++]='0';
        while(x){ t[k++]=char('0'+x%10); x/=10; }
        while(k) obuf[op++]=t[--k];
    }
    inline void putChar(char c){ obuf[op++]=c; }
    inline void flush(){ fwrite(obuf,1,op,stdout); op=0; }
}

const int N=30005;
int par[N];         // 并查集:同一列的点共用一个根
int nxt[N];         // 列内链表:当前衣挂的正下方是哪个
int head[N],tail[N];// 每列(按根索引)的最上面、最下面衣挂

int find(int x){                // 迭代版路径压缩,避免深链递归
    while(par[x]!=x){
        par[x]=par[par[x]];
        x=par[x];
    }
    return x;
}

int main(){
    int T=io::readInt();
    while(T--){
        int n=io::readInt(),m=io::readInt();
        for(int i=1;i<=n;i++){
            par[i]=head[i]=tail[i]=i;
            nxt[i]=0;
        }
        while(m--){
            int x=io::readInt(),y=io::readInt();
            int rx=find(x),ry=find(y);
            if(rx==ry) continue;            // 同一列,忽略
            nxt[tail[ry]]=head[rx];         // y 列最下面接上 x 列最上面
            tail[ry]=tail[rx];              // 新列的最下面变成 x 列的最下面
            par[rx]=ry;                     // 根统一为 y 所在列的根
        }
        for(int i=1;i<=n;i++){
            io::putInt(head[find(i)]);
            io::putChar(' ');
        }
        io::putChar('\n');
    }
    io::flush();
    return 0;
}
