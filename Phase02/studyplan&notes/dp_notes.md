# 总结：
时间复杂度：带状态的回溯 > 记忆化搜索（dfs，递归） ≈ 动态规划  
- 因此带状态回溯只适合**要输出所有方案**的情况  
- 后两者使用于输出“最优答案”的情况
- 特别的，如果要输出 **“（一种）最优方案”**，也应该用后两者，见`P1854`

## 三
### P1854 [IOI 1999] 花店橱窗布置

#### 题目描述

某花店现有 $F$ 束花，每一束花的品种都不一样。至少有同样数量的花瓶，被按顺序摆成一行。花瓶的位置是固定从左到右按 $1\sim V$ 顺序编号，$V$ 是花瓶的数目。

花束可以移动，并且每束花用 $1\sim F$ 的整数标识。所有花束在放入花瓶时必须保持其标识数的顺序。每个花瓶只能放一束花。

每个花瓶的形状和颜色也不相同，因此，当各个花瓶中放入不同的花束时，会产生不同的美学效果，并以美学值（一个整数 $a_{i,j}$）来表示，空置花瓶的美学值为 $0$。在上述的例子中，花瓶与花束的不同搭配所具有的美学值，可以用如下的表格来表示：...

为了取得最佳的美学效果，必须在保持花束顺序的前提下，使花的摆放取得最大的美学值。**每个花束都必须被放入花瓶。** 如果具有最大美学值的摆放方式不止一种，则输出任何一种方案即可。

- 第一行输出一个整数，表示最大的美学值。  
- 第二行输出 $F$ 个整数 $p_1, p_2, \dots, p_F$，其中 $p_i$ 表示花束 $i$ 放入的花瓶编号。所有被放入的花束必须满足：若 $i < j$，则 $p_i < p_j$。

##### 数据范围

- $1 \le F \le 100$，其中 $F$ 表示花束数量。花束编号为 $1 \sim F$。
- $F \le V \le 100$，其中 $V$ 是花瓶数量。
- $-50 \le A_{i,j} \le 50$，其中 $a_{i,j}$ 表示将花束 $i$ 放入花瓶 $j$ 的美学值。


#### 法1：带状态的回溯,会超时
```cpp
#include <climits>

int F, V; //待输入
int maxscore = INT_MIN;
vector<int> best{};
vector<vector<int>> val{}; //待输入,编号都从1开始

void search(int i, int j, vector<int> &state, int &curval  ){ //state里存了前i个花，最后一个在第j瓶
    if(i==F) {
        if(curval>maxscore){
            best = state;
            maxscore = curval;
        }
        return;
    }
    if((V-j)<(F-i)) return;
    for(int k = j+1;k<=V;k++){
        state.push_back(k);
        curval+=val[i+1][k];
        search(i+1,k,state,curval);
        state.pop_back();
        curval-=val[i+1][k];
    }
    
}

int main()
{
    vector<int> state{};
    int curval = 0;
    search(0,0,state,curval);
}

```

#### 法2 动态规划：推式转移；怎么保存最优路径？
1. 
- dp[i][j] 保存最优分数
- pre[i][j] 保存这个最优的时候i-1花所在的花瓶位置
- best 保存沿 pre 倒推得到的完整方案 
```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int F, V;
    cin >> F >> V;

    vector<vector<int>> val(F + 1, vector<int>(V + 1));
    //输入val[][],略

    const int NEG = -1000000000;
    vector<vector<int>> dp(F + 1, vector<int>(V + 1, NEG)); //前i个花，第i个在第j瓶的最优分数
    if(i==F) {
    vector<vector<int>> pre(F + 1, vector<int>(V + 1, 0));
    dp[0][0] = 0;

    for (int i = 0; i < F; i++) {
        for (int j = i; j <= V; j++) {
            if (dp[i][j] == NEG) continue;

            // 和你的回溯一样，枚举下一束花放在哪个瓶
            for (int k = j + 1; k <= V; k++) {
                int score = dp[i][j] + val[i + 1][k];
                if (score > dp[i + 1][k]) {
                    dp[i + 1][k] = score;
                    pre[i + 1][k] = j;
                }
            }
        }
    }

    // 枚举最后一束可能放在哪一个瓶里
    int last = F;
    for (int j = F + 1; j <= V; j++) {
        if (dp[F][j] > dp[F][last]) {
            last = j;
        }
    }
    cout << dp[F][last] << '\n'; //最优的分数

    vector<int> best(F + 1);
    for (int i = F; i >= 1; i--) {
        best[i] = last;
        last = pre[i][last]; //根据pre一步步倒推得到最优的方案
    }

    for (int i = 1; i <= F; i++) {
        if (i > 1) cout << ' ';
        cout << best[i];
    }
    cout << '\n';
}
```
2. 直接拿分数倒推就行。
假设第 i 束花已经确定放在 j 号瓶，那么从左边找一个 k，满足
`dp[i - 1][k] + val[i][j] == dp[i][j]`  
这个 k 就可以作为上一束花的位置。比如 dp[3][5] = 53，第 3 束放在 5 号瓶得 20 分，往左找一个 dp[2][k] = 33 的位置就行。  
这样每束花最多额外扫描一遍瓶子，总共 \(O(FV)\)。`pre` 的作用只是把「事后找一次」改成「更新分数时顺手记下来」。


### 3-5-5 最优路径,不走回头路
**从微观视角转换为宏观视角:在每一行内,只可能"一直向左"或者"一直向右", L和R分别递推,dp取较大者即可**
```cpp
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
```


## 五 序列dp
### 1. 力扣300 最长严格递增子序列
1. dp[i]应该表示什么？ 以a[i]结尾的严格增子列队最大长度（只有长度和当前末尾（用来判断严增）是有效信息）
2. 对每个i，从遍历i以前的j来更新dp[i]
```cpp
if (a[j] < a[i]) {
    dp[i] = max(dp[i], dp[j] + 1);
}
```
### 2. 洛谷p1091 最长“先严增后严减”子列
1的变式，分别计算L[i],R[i],在遍历取`max(L[i]+R[i])` (*类似3-5-5)*
### *3. 等差子列的总个数（一个或两个元素也算A.P. )
 `dp[i][d]` 表示「以位置 `i` 结尾、公差为 `d`、长度至少为 2 的等差子序列个数」

枚举最后两个位置 `j < i`，令 `d = h[i] - h[j]`。这次新增的方案有两类：

- **只选 `j` 和 `i`**，贡献 `1`。
- **把 `i` 接到以 `j` 结尾、公差同为 `d` 的序列后面**，贡献 `dp[j][d]`。
- 单元素方案单独算

```cpp
int ans = n;  // 先算 n 个单元素方案

for (int i = 0; i < n; i++) {
    for (int j = 0; j < i; j++) {
        int d = h[i] - h[j] + offset;  // 把负公差映射到合法下标，下表必须非负
        int added = (dp[j][d] + 1) % MOD;
        dp[i][d] = (dp[i][d] + added) % MOD;
        ans = (ans + added) % MOD;
    }
}
```
这样没有出现的公差默认为0，不影响



### 6 编辑距离
#### 题目

设 $A$ 和 $B$ 是两个字符串。我们要用最少的字符操作次数，将字符串 $A$ 转换为字符串 $B$。这里所说的字符操作共有三种：

1. 删除一个字符；
2. 插入一个字符；
3. 将一个字符改为另一个字符。

$A, B$ 均只包含小写字母。

输入格式

第一行为字符串 $A$；第二行为字符串 $B$；字符串 $A, B$ 的长度均小于 $2000$。

输出格式

只有一个正整数，为最少字符操作次数。  

说明/提示

对于 $100 \%$ 的数据，$1 \le |A|, |B| \le 2000$。

#### 解法
dp[i][j]表示把a的前i个转为b的前j个所需要的最小操作数

**初始化！！！** 经常多开第0行、列 `dp(n+1,m+1)`。但要**单独考虑第0行、列应该取什么**，未必是0

状态转移：
```cpp
// 初始化（length_a+1,length_b+1），全0 
// 初始化第0行第0列！！！
dp[i][0] = i; dp[0][j] = j;
if(a[i-1]==b[j-1]) dp[i][j]=dp[i-1][j-1];
else dp[i][j]=1+min({dp[i-1][j],dp[i][j-1],dp[i-1][j-1]}) //删除，插入，替换
//验证:dp[1][1]也正确
```


## 6 序列dp 
### 共性
**状态转移找子区间；转移顺序，最外层按区间长度，第二层按区间起始位置,（第三层枚举切分位置）**
### p1880 环形石子归并：通过把环形切开，划归为线性归并
1. 输入数组v
2. 构造数组vd,是把v复制一遍，形如ABCDABCD
3. 对这个数组vd，进行线性石子归并，枚举dp[i][i+n-1]，i从1到n（假设下标从1开始）

### 力扣647-回文子串个数
```
dp[i][j] = dp[i+1][j-1] + (dp[i+1][j] - dp[i+1][j-1]) + (dp[i][j-1] - dp[i+1][j-1]);
if (huiwen(i,j)) dp[i][j]+=1;
//特别地，dp[i][i]=1,dp[大][小]=0，保证长度为2的时候正确
```

### P1435 求出将给定字符串变成回文词所需要插入的最少字符数
**从特殊（对称）情况入手，看看能不能推广到一般情况**
dp[i][j]
1. 当两端字符相同时，dp[i][j]=dp[i+1][j-1]
2. 当两端字符不同时，最终一定会在左边或右边配上一个相同的  
进而可以分类：dp[i][j]=min(dp[i][j-1],dp[i+1][j])+1
3. 边界条件：dp[i][i]=0;dp[large][small]=0;

