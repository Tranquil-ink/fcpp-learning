#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
/* 
题目描述
我有一个在数学学院的好朋友chx。面对陌生人，他有时会显得很腼腆，尤其是面对女生。不过最近我有一次遇到他，他突然正色起来，郑重地告诉我，大约是说他和一个生科的女生开始了来往，然而又遇到了一个难题。他的女朋友作为未来生物学家，她明确表示她绝不相信所谓星座，而只相信科学，更准确地说，只相信DNA。她从chx和她自己身上取出了一些体细胞，然后从中提取出了两人的DNA，她说她要从DNA的相似程度来判断两人是否合适。

顺便说一句，DNA可以简单看做是由四种碱基A，G，C，T组成的序列，他的女朋友是用如下规则来衡量两段DNA序列的相似程度的：

首先规定一个相似矩阵S，例如：

A G C T
A 10 -1 -3 -4
G -1 7 -5 -3
C -3 -5 9 0
T -4 -3 0 8

它是一个对称矩阵。假设待比较的两个DNA片段分别为A和B，其中

片段A：AGACTAGTTAC
片段B：CGAGACGT

很显然，它们的长度并不相等，而这是常常发生的，因此，需要选择某一种方式将它们对齐，比如说下面这种方式

片段A：AGACTAGTTAC
片段B：CGA---GACGT

其中的‘-’只是一个占位符。现在两个串就对齐了。然而出现了占位符也是二者不相似的体现，占位符越多，显然也就越不相似。
她给出的计算两个片段相似程度的方法是，将它们逐一对齐之后，比如第一个碱基A和C已经对齐，查看矩阵中这两个碱基的相似程度，
在这个例子中，S[A][C]=-3，总相似度就是把这一对对对齐的碱基的相似度加起来，然后再加上占位符的个数与某个常数d（它表示对于占位符惩罚的权重，它是一个负数）的乘积。

在这个例子中，首先将一对对碱基的相似度加起来，即

S[A][C] + S[G][G] + S[A][A] + S[G][G] + S[T][A] + S[T][C] + S[A][G] + S[C][T] = (-3) + 7 + 10 + 7 + (-4) + 0 + (-1) + 0 = 16

然后加上对于占位符的惩罚，假设d = -5，其中一共出现了3个占位符

16 + 3 * (-5) = 1

所以相似度就是1。

然后片段的对齐方式是有很多种的（但是绝不能改变碱基间的相对顺序，也就是说，只能往里面插入一些占位符），
最后总的相似度应为对于所有对齐方式所算出的相似度取最大值。而DNA片段常常非常长，手工计算是非常繁琐且容易出错，所以chx和他的女友希望我能帮他们算一算这些片段的相似程度。
而我一下就想出了一个极其巧妙的算法，然而我最近非常忙，所以我把算法的思想告诉了你，你现在只需要把它用代码实现后填入下面的方框里面，然后点击“提交”，它就会立刻以电子邮件的方式投递到chx的邮箱，从而解决这个问题。

关于输入
输入文件的第一行是测试数组的组数M。

每组数据的前4行是相似矩阵S，它是对称矩阵，并且每一行从左到右以及每一列从上到下分别表示A，G，C，T（和题目叙述中的矩阵一致）。矩阵中的元素均为整数。

接下来是占位符惩罚权重d的值（整数）。

随后是需要比对的DNA片段的对数N。

接下来的2N行，是需要比对的片段A和片段B，一共N对。每对总是先出现片段A（独占一行），接着出现片段B（独占一行）。

关于输出
对于每一组测试数据，首先打印测试数据的组号“Case #n”，n即为组号。

之后对于每一对片段A和片段B，打印包括1行：

第1行是（对于所有对齐方式的最大）相似度。 */


//使用dp
//联想编辑距离，但只允许删除操作：dp[i][j]表示把a的前i个变换到b的前j个对齐之后的最大相似度,包含惩罚
string a, b;
vector<vector<int>> v(4,vector<int>(4,0));
vector<vector<int>> dp{};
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
            dp.resize(la+1,vector<int>(lb+1,0));
            for(int i=1;i<=la;i++) dp[i][0] = i*d;
            for(int j=1;j<=lb;j++) dp[0][j] = j*d;

            for(int i=1;i<=la;i++){
                for(int j=1;j<=lb;j++){

                    dp[i][j]=max({dp[i-1][j-1]+v[aint[i-1]][bint[j-1]], dp[i-1][j]+d,dp[i][j-1]+d});
                }
            }



            int result = dp[la][lb] ;
            cout<<result<<'\n';
        }
    }


    return 0;
}
