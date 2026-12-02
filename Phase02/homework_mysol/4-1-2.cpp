#include <iostream>
#include <vector>
#include <string>
using namespace std;

/* 题目描述
考完计算概论B后,阿福开始浪的飞起.最近阿福发现一个有趣的游戏.在他的面前有n个积木，从左至右每个积木的高度为Hi，
其中Hi为正整数，1 ≤ i ≤ n, 现在他想要用高度较小的积木来重新搭建该图形，同时还要保持原图形中相邻积木高度的相对关系。

即新积木堆的高度Ti需要满足：

若Hi = Hi+1，则Ti = Ti+1
若Hi > Hi+1，则Ti > Ti+1
若Hi < Hi+1，则Ti < Ti+1

请问新积木堆的高度总和最小是多少？

关于输入
两行
第一行一个正整数，表示积木的个数n (n ≤ 1000000)
第二行包含n正整数，表示从左至右各积木的高度Hi (Hi ≤ 100000)，相邻两数用空格隔开

关于输出
一个整数，表示经缩小后所需的最小积木高度之和 */

//R[i]表示以下标i开头的严格减子列的最大长度

int main() {
    int n;
    cin>>n;
    vector<int> h(n+1,0);
    vector<int> hnew(n+1,0);
    for(int i=1;i<=n;i++){
        cin>>h[i];
    }

    vector<int> R(n+1,1);
    vector<int> L(n+1,1);
    for(int i=n-1;i>=1;i--){
        
        if(h[i]==h[i+1]) R[i] = R[i+1];
        if(h[i]>h[i+1]) R[i] = R[i+1]+1;

    }

    for(int i=2;i<=n;i++){
        
        if(h[i]==h[i-1]) L[i] = L[i-1];
        if(h[i]>h[i-1]) L[i] = L[i-1]+1;

    }

/*     for(int i=1;i<=n;i++){
        if(h[i]>h[i-1]){
            hnew[i]=max(hnew[i-1]+1,R[i]);
        }
        else if(h[i]==h[i-1]){
            hnew[i]=hnew[i-1]; //这时必然有R[i-1]==R[i]
        }
        else hnew[i] = R[i]; //这时必然有hnew[i-1]>=R[i-1]>R[i]=hnew[i]

    } */

    for (int i=1;i<=n;i++){
        hnew[i]=max(L[i],R[i]);
    }
    long long sum=0;
    for(int i=1;i<=n;i++){
        sum+=hnew[i];
    }

    cout<<sum<<endl;
    
    return 0;
}