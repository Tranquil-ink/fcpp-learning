#include <iostream>
#include <vector>
#include <string>
using namespace std;

/* 题目描述
我们称一个字符的数组S为一个序列。对于另外一个字符数组Z,如果满足以下条件，则称Z是S的一个子序列：（1）Z中的每个元素都是S中的元素（2）Z中元素的顺序与在S中的顺序一致。例如：当S = (E,R,C,D,F,A,K)时，（E，C，F）和（E，R）等等都是它的子序列。而（R，E）则不是。
现在我们给定两个序列，求它们最长的公共子序列的长度。

关于输入
一共两行，分别输入两个序列

关于输出
一行，输出最长公共子序列的长度。 */

//dp[i][j]表示序列1的前i个和序列2的前j个的最长公共子列长度
//状态转移:讨论最后一个元素是否相同


int main() {
    string s1;
    string s2;
    cin>>s1>>s2;
    int l1 = s1.length();
    int l2 = s2.length();
    vector<vector<int>> dp(l1 + 1,vector<int>(l2+1,0));
    // dp[0][0] = static_cast<int> (s1[0]==s2[0]);    多初始化了一行一列为0，就不用初始化dp[0][0]了
    for(int i=1;i<=l1;i++){
        for(int j=1;j<=l2;j++){
            if(s1[i-1]==s2[j-1]) dp[i][j]=dp[i-1][j-1]+1;
            else dp[i][j] = max(dp[i-1][j],dp[i][j-1]);
        }
    }
    cout<<dp[l1][l2]<<endl;



    return 0;
}