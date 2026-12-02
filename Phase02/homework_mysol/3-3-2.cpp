/* 题目描述
将一个没有重复元素的集合A分成若干个非空子集，使得A中每个元素属于且仅属于一个子集，那么这些子集构成的集合称为A的一个划分。
现在给定集合的元素个数n，希望知道有多少种不同的划分（假定集合本身属于一种划分），当n=0的时候，也认为有一种划分。
例如，n=3 时，A={1，2，3}的所有划分如下：
{ {1} ， {2} ， {3} }
{ {1 ， 2} ， {3} }
{ {1 ， 3} ， {2} }
{ {1} ， {2 ， 3} }
{ {1 ， 2 ， 3} }

一共有5种。

关于输入
若干行整数，每行一个整数n，当为-1时结束

关于输出
每行对应的集合划分数（假设可以用long表示） */

#include <iostream>
#include <vector>
#include <string>
using namespace std;

//dp[i][j]表示前i个数字分成j组有几种方法

vector<vector<long long>> dp{};
vector<int> v{};

int main() {
    int m;
    while(cin>>m){
        if(m==-1) break;
        int N= m;
        if(N==0){
            cout<<1<<'\n';
            continue;
        }
        dp.assign(N+1,vector<long long> (N+1,0));
        dp[1][1]=1;
        for(int j=2;j<=N;j++){
            dp[1][j]=0;
        }
        for(int i=2;i<=N;i++){
            for(int j=1;j<=N;j++){
            if(i<j) break; //默认为0
            dp[i][j]+=dp[i-1][j]*j;
            if(j-1>=1){
                dp[i][j]+=dp[i-1][j-1];
            }
        }
        }
        long long sum=0;
        for(int j=1;j<=N;j++){
            sum+=dp[N][j];
        }
        cout<<sum<<endl;


    }


    
    return 0;
}