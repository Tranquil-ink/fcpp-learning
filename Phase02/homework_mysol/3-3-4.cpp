/* 题目描述
会下国际象棋的人都很清楚：皇后可以在横、竖、斜线上不限步数地吃掉其他棋子。如何将8个皇后放在棋盘上（有8 * 8个方格），使它们谁也不能被吃掉！这就是著名的八皇后问题。
对于某个满足要求的8皇后的摆放方法，定义一个皇后串a与之对应，即a=b1b2...b8，其中bi为相应摆法中第i行皇后所处的列数。已经知道8皇后问题一共有92组解（即92个不同的皇后串）。
给出一个数b，要求输出第b个串。串的比较是这样的：皇后串x置于皇后串y之前，当且仅当将x视为整数时比y小

关于输入
第1行是测试数据的组数n，后面跟着n行输入。每组测试数据占1行，包括一个正整数b(1 <= b <= 92)

关于输出
n行，每行输出对应一个输入。输出应是一个正整数，是对应于b的皇后串 */



#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;



const int T = 8;

vector<int> usedcol(T,0);

//主队角线 i-j = -7 ~ 7； i-j+7 = 0 - 14 
//次对角线 i+j = 0 - 14

vector <int> useddiag((2*T-1),0);
vector <int> usedanti((2*T-1),0);
vector <long long> res{};
string state{};

void search(int i){
    if (i==T) {
        res.push_back(stoll(state));
    }
    for(int j = 0; j<T;j++){
        if(!usedcol[j]&&!useddiag[i-j+T-1]&&!usedanti[i+j]){
            state+=(char)(j+'1');
            usedcol[j]=1;
            useddiag[i-j+T-1]=1;
            usedanti[i+j]=1;
            search(i+1);
            state.erase(state.length()-1);
            usedcol[j]=0;
            useddiag[i-j+T-1]=0;
            usedanti[i+j]=0;
        }
    }

}

int main() {
    search(0);
    sort(res.begin(),res.end());
    int n;
    cin>>n;
    while(n--){
        int m;
        cin>>m;
        cout<<res[m-1]<<'\n';
    }
    return 0;
}

