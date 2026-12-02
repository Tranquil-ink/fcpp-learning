#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

/* 题目描述
帅帅经常跟同学玩一个矩阵取数游戏：对于一个给定的n行*m列的矩阵，矩阵中的每个元素aij均为非负整数。游戏规则如下：
1. 每次取数时须从每行各取走一个元素，共n个。m次后取完矩阵所有的元素；
2. 每次取走的各个元素只能是该元素所在行的行首或行尾；
3. 每次取数都有一个得分值，为每行取数的得分之和；每行取数的得分 = 被取走的元素值*i，其中i表示第i次取数（从1开始编号）；
4. 游戏结束总得分为m次取数得分之和。
帅帅想请你帮忙写一个程序，对于任意矩阵，可以求出取数后的最大得分。

关于输入
包括n+1行；
第一行为两个用空格隔开的整数n和m。
第2~n+1行为n*m矩阵，其中每行有m个用单个空格隔开

l<=n，m<=80，1<=aij<=1000

关于输出
仅包含1行，为一个整数，即输入矩阵取数后的最大的分。 */



// dp[i][j] 表示 当前在原下标[i,j]时能够获得的最大分数
/* dp[i][j] = max((dp[i-1][j] + v[l][i-1]) , (dp[i][j+1] + v[l][j+1])) * (n+1-i-j);
dp[1][n] = 0;
 */





int main() {
    int m,n;
    cin>>n>>m;
    vector<vector<int>> v(n+1,vector(m+2,0));
    for (int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cin>>v[i][j];
        }
    }

    vector<vector<int>> dp(m+2,vector<int>(m+2,0));
    vector<int> best(n+1,0);
    for(int l=1;l<=n;l++){
        dp.assign(m+2,vector<int>(m+2,0));
        for(int i=1;i<=m;i++){
            for(int j=m;j>=0;j--){
                dp[i][j] = max((dp[i-1][j] + v[l][i-1] * (m-1+i-j)) , (dp[i][j+1] + v[l][j+1] * (m-1+i-j)));
            }
        }
        for(int i =1;i<=m;i++){
            best[l]=max(best[l],dp[i][i]+v[l][i]*m);
        }

    }

    int sum = 0;
    for(auto c  : best){
        sum+=c;
    }
    cout<<sum<<'\n';
    

       return 0;
}