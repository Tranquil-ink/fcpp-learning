#include <iostream>
#include <vector>
#include <string>
#include <cmath>
using namespace std;

/* 题目描述
请从4个字符串中找出最长的公共前缀。

关于输入
输入有4行。每行输入是一个字符串（可能包含空格），长度不超过255个字符。

关于输出
所有输入字符串的公共前缀。如果没有公共前缀，则程序不输出内容。 */

int main() {
    vector<string> v(4, string{});
    int minl=256;
    for(int i=0;i<4;i++){

        getline(cin,v[i]);
        minl = min(minl,(int)v[i].length());

    }
    for(int j=0;j<minl;j++){
        bool b = true;
        for(int i=1;i<4;i++){
            if(v[0][j]!=v[i][j]) {
                b = false;
                break;
            }
        }
        if(b==true) cout<<v[0][j];
    }
    cout<<'\n';
    
    
    return 0;
}