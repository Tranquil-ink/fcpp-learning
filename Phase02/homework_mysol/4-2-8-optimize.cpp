#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;



//使用dp
//联想编辑距离，但只允许删除操作：dp[i][j]表示把a的前i个变换到b的前j个对齐之后的最大相似度,包含惩罚
string a, b;
vector<vector<int>> v(4,vector<int>(4,0));
vector<int> dp{};
int N,d;


int index(char c){
    switch (c)
    {
    case 'A':
        return 0;
        break;
    case 'G':
        return 1;
        break;
    case 'C':
        return 2;
        break;
    case 'T':
        return 3;
        break;
    }

}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M;
    cin>>M;

    for(int num=1;num<=M;num++){
        cout<<"Case #"<<(num)<<'\n';
        for(int i=0;i<4;i++){
            for(int j=0;j<4;j++){
                cin>>v[i][j];      
            }
        }
        cin>>d;
        cin>>N;
        while(N--){
            cin>>a>>b;

            int la = a.length();
            int lb = b.length();
            vector<int> aint{};
            vector<int> bint{};
            for(int i=0;i<la;i++) {
                aint.push_back(index(a[i]));
            }
            for(int i=0;i<lb;i++) {
                bint.push_back(index(b[i]));
            }

            dp.resize(lb+1,0);
            int prev; //存左上角

            for(int j=0;j<=lb;j++) dp[j] = j*d;
            for(int i=1;i<=la;i++){
                prev=dp[0];
                dp[0] = i*d;
                for(int j=1;j<=lb;j++){
                    int x1 = prev + v[aint[i-1]][bint[j-1]];
                    int x2 = dp[j]+d;
                    int x3 = prev + d;
                    prev = dp[j];
                    dp[j]=max({x1,x2,x3});
                }
            }




            int result = dp[lb];
            cout<<result<<'\n';
        }
    }


    return 0;
}
