#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

string s1 = "if";
string s2 = "switch";
string s3 = "for";
string s4 = "while";

int count(string s, string &target){
    int len = target.length();
    int count =0;
    if(s.length()<len) return count;
    for(int i=0; i<=s.length()-target.length();i++){
        if(s.substr(i,len)==target) count++;
    }
    return count;
}

void sum(string s, int &a, int&b){
    a+=count(s,s1)+count(s,s2);
    b+=count(s,s3)+count(s,s4);
}


int main() {
    int for1=0;
    int switch1=0;
    int for2=0;
    int switch2=0;
    int n1;
    cin>>n1;
    cin.ignore();
    while(n1--){
        string s;
        getline(cin,s);
        sum(s,switch1,for1);
    }

    int n2;
    cin>>n2;
    cin.ignore();
    while(n2--){
        string s;
        getline(cin,s);
        sum(s,switch2,for2);
    }

/*     cout<<switch1<<' '<<for1; */
    if(switch1==switch2 && for1==for2) cout<<"Yes";
    else cout <<"No";


    
    return 0;
}