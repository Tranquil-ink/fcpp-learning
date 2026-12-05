#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

/* 题目描述
假设某国际发行了n种不同面值的邮票，并且规定每张信封上最多只允许贴m张邮票。
连续邮资问题要求对于给定的n和m的值，给出邮票面值的最佳设计，使得可在一张信封上贴出从邮资1开始，
增量为1的最大连续邮资区间。例如当n＝5和m＝4时，面值为（1，3，11，15，32）的5种邮票可以贴出邮资的最大连续邮资区间是1到70。

关于输入
输入数据每一行给出2个正整数n和m的值（1<=n，m<=9），最后以0 0 表示文件结束。

关于输出
对于输入中每一行的正整数n和m，将最大连续邮资区间输出。 */

int n,m;

int ans;

void dfs(int kinds, int last, int R, vector<int> &dp){
    if(kinds==n){
        ans = max(ans,R);
        return;
    }
    for(int next =last+1;next<=R+1;next++){
        vector<int> ndp = dp;
        ndp.resize(m*next+1,m+1);
        for(int i=next;i<=m*next;i++){
            ndp[i]=min(ndp[i],ndp[i-next]+1);
        }
        int newR = m*next;
        for(int i=R+1;i<=m*next;i++){
            if(ndp[i]>m){
                newR = i-1;
                break;
            }
        }

        dfs(kinds+1,next,newR,ndp);
    }
}



int main() {
    
    while(cin>>n>>m&&(n!=0||m!=0)){
        ans=0;
        vector<int> dp(m+1,0);
        for(int i=1;i<=m;i++){
            dp[i]=i;
        }
        dfs(1,1,m,dp);
        cout<<ans<<'\n';

    }
    
    return 0;
}