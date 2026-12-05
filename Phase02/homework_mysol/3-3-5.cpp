#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
using namespace std;

// 题目描述
/* 给定一个包含n个单词的英文词典和m个只由英文字母组成的字符串。
判断这些字符串能否由词典中的单词组成。
比如词典中包含5个单词："Jim", "and", "cat","like", "dog"
这些单词能组成"Jimlikecatanddog"、"doglikecatandcatlikedog"等，
但是不能组成"catlikeme"

为了简化问题，所有的字母都是小写,而且词典中的所有单词长度都一样。

关于输入
第一行两个正整数，n和m（n，m都不超过100）；
接下来n行，每行一个单词，每个单词长度不超过20；
接下来m行，每行一个字符串，长度不超过1000；

关于输出
m行，表示词库中的单词能否组成该字符串，能输出"Yes"，不能输出"No"。 */

int main() {
    int n,m;
    cin>>n>>m;
    vector<string> dict(n);
    for(int i=1;i<=n;i++){
        cin>>dict[i-1];
    }
    string s;

    
    for(int i=1;i<=m;i++){

        cin>>s;
        if(s.length()%dict[0].length()!=0) {cout<<"No\n"; continue;}

        istringstream iss(s);
        bool yes = true;
        for(int j=0;j<s.length()/dict[0].length();j++){
            string parse{};
            char c;
            for(int k=1;k<=dict[0].length();k++){
            iss.get(c);
            parse+=c;}
            if(find(dict.begin(),dict.end(),parse)==dict.end()) {cout<<"No\n"; yes=false; break;}

        }
        if(yes) cout<<"Yes"<<'\n';      

    }
    
    return 0;
}