#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

/* 题目描述
给定一个n*m的方格棋盘，第i行第j列的方格价值为W(i, j)。现在你从第一行的任选方格出发，可以选择向南、向西或者向东走，但是不能重复经过相同的格子（即不能走回头路），一直到第n行的任意一个方格为止。

请你设计一条路径，使得从开始到结束所经过的所有方格的价值和最大。

关于输入
输入包含多组数据。

每组数据第一行为两个整数n和m（1<=n, m<=200），表示棋盘大小。下接一个n*m的整数矩阵，描述价值矩阵，
W(i,j)在[-1000, 1000]之内。

关于输出
对于每一组数据，输出一个整数，表示最大的价值。 */

int n,m;
vector<vector<int>> w{};

vector<vector<int>> dp{};
vector<int> L{};
vector<int> R{};

bool canreach(int i, int j){
    return(i>=0&&i<n&&j>=0&&j<m);
}




int main() {
    while (cin>>n>>m)
    {
        w.assign(n+1,vector<int>(m,0));  //第0行初始化为0,避免分类讨论
        R.assign(m,0);
        L.assign(m,0);
        dp.assign(n+1,vector<int>(m,0));
        for(int i =1;i<=n;i++){
            for(int j=0;j<m;j++){
                cin>>w[i][j];
            }
        }

        for(int i=1;i<=n;i++){
            L[0] = w[i][0] + dp[i-1][0];  
            R[m-1]=w[i][m-1] + dp[i-1][m-1];


            for(int j=1;j<m;j++){
                L[j] = max(dp[i-1][j],L[j-1]) + w[i][j];
                R[m-1-j] = max(dp[i-1][m-1-j],R[m-j]) + w[i][m-1-j];    
            }

            for(int j=0;j<m;j++){
                dp[i][j] = max(L[j],R[j]);
            }

        }
        cout<<*max_element(dp[n].begin(),dp[n].end())<<'\n';

    }
    

    
    return 0;
}