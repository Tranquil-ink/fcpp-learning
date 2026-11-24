#include <iostream>
#include <vector>
#include <string>
using namespace std;

// 题目描述
// 在幼儿园中，老师安排小朋友做一个排队的游戏。首先老师精心的把数目相同的小男孩和小女孩编排在一个队列中，每个小孩按其在队列中的位置发给一个编号（编号从0开始）。
/* 然后老师告诉小朋友们，站在前边的小男孩可以和他后边相邻的小女孩手拉手离开队列，剩余的小朋友重新站拢，再按前后相邻的小男孩小女孩手拉手离开队列游戏，如此往复。
由于教师精心的安排，恰好可以保证每两个小朋友都能手拉手离开队列，并且最后离开的两个小朋友是编号最小的和最大的两个小朋友。
（注：只有小男孩在前，小女孩在后，且他们两之间没有其他的小朋友，他们才能手拉手离开队列）。
请根据老师的排队，按小女孩编号从小到大的顺序，给出所有手拉手离开队列的小男孩和小女孩的编号对。 */

// 关于输入
// 用一个字符串代表小朋友队列。字符串中只会出现两个字符，分别代表小男孩和小女孩，首先出现的字符代表小男孩，另一个字符代表小女孩。小孩总数不超过100

// 注意：只会出现两个字符不代表只会出现括号()

// 关于输出
// 按小女孩编号顺序，顺序输出手拉手离开队列的小男孩和小女孩的编号对，每行一对编号，编号之间用一个空格分隔。

struct Child{
    int gender; //1boy0girl
    int index;
};



void game(vector<Child> &v, vector<Child> &st){
    for(auto c:v){
        if(c.gender==1){
            st.push_back(c);
        }
        else{
            cout<<st[st.size()-1].index<<' '<<c.index<<'\n';
            st.pop_back();
        }
    }

}

int main() {
    char a,b;
    cin.get(a);
    vector<Child> v{{1,0}};
    vector<Child> st{};
    char c;
    int i = 1;
    while(cin>>c){
        if(c==a){
            v.push_back({1,i});
        }
        else{
            v.push_back({0,i});
        }
        i++;
    }


    game(v,st);
    return 0;
}