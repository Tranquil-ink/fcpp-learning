#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// 关于输入
// // 输入第一行有两个整数T（1 ≤ T ≤ 1000）和M（1 ≤ M ≤ 100），用一个空格隔开，T代表总共能够用来采药的时间，M代表山洞里的草药的数目。接下来的M行每行包括两个在1到100之间（包括1和100）的整数，
// 分别表示采摘某株草药的时间和这株草药的价值。

// 关于输出
// 输出包括一行，这一行只包含一个整数，表示在规定的时间内，可以采到的草药的最大总价值。




int main() {
    int T,M;
    cin>>T>>M;
    vector<int> cost(M+1,0);
    vector<int> val(M+1,0);
    vector<vector<int>> v(T+1,vector<int>(M+1,0));

    for(int i =1;i<=M;i++){
        cin>> cost[i] >>val[i];
    }
    for(int t=1;t<=T;t++){
        for(int i=1;i<=M;i++){
            if((t-cost[i])<0) {v[t][i]=v[t][i-1]; continue;}
            v[t][i]=max(v[t][i-1],val[i]+v[t-cost[i]][i-1]);
        }
    }
    cout<<v[T][M];

    
    return 0;
}