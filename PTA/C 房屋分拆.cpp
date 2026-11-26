/*# C 房屋分拆

## 题目描述

厂长买了一整间房屋作为车间,现准备将整个房屋分成若干个车间。装修公司规定分拆房屋的
价格等于被分拆房屋的面积。如想将面积为 200 的房间分拆为面积 80、70 和 50 的三个车间,
第一次将房屋分拆为面积 120 和 80 的两个房间,花费 200;第二次将面积为 120 的房间分拆为
面积 70 和 50 的两个房间,花费 120,总花费为 320。如果采用另一种方案,第一次将面积 200
的房屋分拆为 150 和 50,花费 200,第二次将面积 150 的房间分拆为 80 和 70 的房间,花费 150,
则总花费为 350。显然第一种方案花费更少。请编写程序为厂长设计花费最少的分拆方案。

## 输入格式

输入为两行,第一行为一个整数 n,表示所需的车间数量。第二行为 n 个正整数,以空格间隔,
给出每个车间需要的面积。n 不超过 100000,且保证最终结果小于 2^31。

## 输出格式

输出为一个整数,表示将整个房屋分拆为 n 个车间所需的最少花费。

## 输入样例

8
1 1 1 1 2 3 4 5

## 输出样例

49
*/
#include<bits/stdc++.h>
using namespace std;

namespace io{                       // 缓冲输入:100000 个数,10 ms 时限
    const int S=1<<16;
    char buf[S]; int p=0,l=0;
    inline int gc(){
        if(p==l){ l=(int)fread(buf,1,S,stdin); p=0; if(l==0) return -1; }
        return buf[p++];
    }
    inline long long readInt(){
        int c=gc();
        while(c!=-1&&(c<'0'||c>'9')) c=gc();
        long long x=0;
        while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gc(); }
        return x;
    }
}

int a[100005];

int main(){
    int n=(int)io::readInt();
    for(int i=0;i<n;i++) a[i]=(int)io::readInt();
    sort(a,a+n);                    // 先把原始车间按面积排好
    vector<long long> q;            // 第二次及以后合并出的面积,天然非降序
    q.reserve(n);
    int i=0,j=0;                    // i 指向 a,j 指向 q
    long long ans=0;
    for(int k=1;k<n;k++){
        long long x,y;              // 每次取当前最小的两块合并
        if(i<n&&(j>=(int)q.size()||a[i]<=q[j])) x=a[i++];
        else x=q[j++];
        if(i<n&&(j>=(int)q.size()||a[i]<=q[j])) y=a[i++];
        else y=q[j++];
        ans+=x+y;
        q.push_back(x+y);
    }
    printf("%lld\n",ans);
    return 0;
}
