#include <iostream>
#include <vector>
#include <string>
#include <climits>
using namespace std;

/* 题目描述
现摆一排 N 堆石子（N ≤ 100），要将石子有次序地合并成一堆。规定每次只能选取相邻的两堆合并成新的一堆，并将新的一堆的石子数，记为该次合并的得分。编一程序，由文件读入堆数 N 及每堆的石子数（ ≤ 20）。选择一种合并石子的方案，使所做 N－1 次合并，得分的总和最小。

关于输入
第一行为石子堆数 N；第二行为每堆石子数，数字之间用一个空格分隔。

关于输出
最小的得分总和。 */

//dp[i][j] 表示归并i-j的石子对应对最大分数
//dp[i][j] = sum[i][j] + dp[i][k] + dp[k+1][j]

int main() {
    int N;
    cin>>N;
    vector<int> v(N+1,0);
    for(int i=1;i<=N;i++){
        cin>>v[i];
    }

    vector<vector<int>> sum(N+1,vector(N+1,0));
    for(int i=1;i<=N;i++){
        for(int j=1;j<=N;j++){
            if(j>i){
                for(int k=i;k<=j;k++){
                    sum[i][j]+=v[k];
                }
            }
        }
    }

    vector<vector<int>> dp(N+1,vector(N+1,0));
    for(int len=1; len<N;len++){
        for(int i=1;i<=N-len;i++){
            dp[i][i+len] = INT_MAX; //只是为了使k循环中的min有效，不要在全局初始化的时候就设成intmax，因为需要dp[i][i]=0
            for(int k=i;k<=i+len-1;k++){  //注意一边只有一堆也可以，所以k从i开始
                dp[i][i+len] = min(dp[i][i+len],(sum[i][i+len]+dp[i][k]+dp[k+1][i+len]));
            }
        }
    }
    cout<<dp[1][N];

   
    return 0;
}