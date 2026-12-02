#include <iostream>
#include <vector>
#include <string>
#include <climits>
#include <cmath>
using namespace std;

/* 题目描述
政府在某山区修建了一条道路，恰好穿越总共m个村庄的每个村庄一次，没有回路或交叉，任意两个村庄只能通过这条路来往。
已知任意两个相邻的村庄之间的距离为di（为正整数），其中，0 < i < m。
为了提高山区的文化素质，政府又决定从m个村中选择n个村建小学（设 0 < n < = m < 500 ）。
请根据给定的m、n以及所有相邻村庄的距离，选择在哪些村庄建小学，才使得所有村到最近小学的距离总和最小，计算最小值。

关于输入
第1行为m和n，其间用空格间隔
第2行为(m-1) 个整数，依次表示从一端到另一端的相邻村庄的距离，整数之间以空格间隔。

例如
10 3
2 4 6 5 2 4 3 1 3
表示在10个村庄建3所学校。第1个村庄与第2个村庄距离为2，第2个村庄与第3个村庄距离为4，
第3个村庄与第4个村庄距离为6，...，第9个村庄到第10个村庄的距离为3。

关于输出
各村庄到最近学校的距离之和的最小值。 */

//d[i]表示i到i+1的距离oo
//dp[i][j]表示前i个村修j所小学的最小距离和
//最终情况下，所有村庄被分成连续的几段，每一段属于1个小学，小学放在这段村落中间的村子
//算出cost[i][j],为到(i+j)/2的距离之和
//动态规划：dp[i][j]=max(dp[k][j-1]+cost[k+1][i])


int main() {
    int m,n;
    cin>>m>>n;

    //pos[]
    vector<int> pos(m+1,0);
    for(int i=2;i<=m;i++){
        cin>>pos[i];
        pos[i]+=pos[i-1];  
    }

    //cost[][]
    vector<vector<int>> cost(m+1,vector<int>(m+1,0));
    for(int i=1;i<=m;i++){
        for(int j=1;j<=m;j++){
            int mid = (i+j)/2;
            for(int l=i;l<=j;l++){
                cost[i][j]+=abs(pos[l]-pos[mid]);
            }
        }
    }

    //dp
    vector<vector<int>> dp(m+1,vector<int>(n+1,0));
    for(int i=1;i<=m;i++){
        for(int j=1;j<=n;j++){
            if(j==1) dp[i][j]=cost[1][i];
            else if(i>=j){
                dp[i][j]=INT_MAX;
                for(int k=1;k<i;k++){
                    dp[i][j] = min(dp[i][j], dp[k][j-1]+cost[k+1][i]);
                }
            }
        }
    }

    cout<<dp[m][n]<<'\n';

    
    return 0;
}