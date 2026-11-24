#include <iostream>
#include <vector>
#include <string>
using namespace std;

/* 题目描述
随着最后通牒的递出，C国的总攻也开始了，由于C国在地形上的优势，C国总司令下令采用水攻，剿灭A国最后的有生力量。
地形图是一个M*N的矩阵，矩阵上每一个点都对应着当前点的高度。C国总司令将选择若干个点进行放水（放水……这个词很好很强大好嘛……）。根据水往低处流的特性，水可以往四个方向的流动，
被淹的地方的水面高度便和放水点的高度一样。然而，A国不是一马平川的，所以总会有地方是淹没不到的。你的任务很简单，判断一下A国司令部会不会被淹没掉。
我们将给你完整的地形图，然后给出A国司令部所在位置，给出C国将在哪几个点进行放水操作。你所需要的，就是给出A国司令部会不会被水淹。如果被水淹了，那么就意味着，战争结束了，否则，战争也会结束（八成被水包围了……）

关于输入
第一行：一个整数K，代表数据组数。
对于每一组数据：
第1行：符合题目描述的两个整数 M (0 < M <= 200)、N (0 < N <= 200)。
第2行至M+1行：每行N个整数，以空格分开，代表这个矩阵上的各点的高度值 H (0 <= H <= 1000)。
第M+2行：两个整数 I (0 < I <= M)、J (0 < J <= N)，代表司令部所在位置。
第M+3行：一个整数 P (0 < P <= M * N)，代表放水点个数。
第M+4行至M+P+4行：每行两个整数 X (0 < X <= M)、Y (0 < Y <= N)，代表放水点所在位置。

关于输出
对于每组数据，输出一行，如果被淹则输出Yes，没有则输出No。 */

vector<vector<int>> h{};
vector<vector<bool>> soaked{};

/* bool inmap(int i, int j){
    return(i>=0&&i<h.size()&&j>=0&&j<h[0].size());
} */

int dx[] = {-1,0,1,0};
int dy[] = {0,-1,0,1};

void dfs(int i, int j, int h0, vector<vector<bool>> &vis){
    
    vis[i][j] = true;
    for(int k=0;k<4;k++){
        int x1 = i+dx[k];
        int y1 = j+dy[k];
        if(x1>=0&&x1<h.size()&&y1>=0&&y1<h[0].size()){
            if(h[x1][y1]<=h0&&!vis[x1][y1]){
                soaked[x1][y1]=true;
                dfs(x1,y1,h0,vis);
                
            }
        }
    }
}

int main() {

    int k;
    cin>>k;
    while(k--){

    int m,n;
    cin>>m>>n;
    h.assign(m,vector<int>(n,0));
    soaked.assign(m,vector<bool>(n,0));
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            cin>>h[i][j];
        }
    }
    int x0,y0;
    cin>>x0>>y0;
    x0--;
    y0--;
    int p;
    cin>>p;
    while(p--){
        int xflush,yflush;
        cin>>xflush>>yflush;
        soaked[xflush][yflush]=true;
        vector<vector<bool>> vis(m,vector<bool> (n,0));
        dfs(xflush,yflush,h[xflush][yflush],vis);
    }
    string result = (soaked[x0][y0]) ? "Yes" : "No";
    cout <<result<<endl;
}



    
    return 0;
}