#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

/* 题目描述
回数猜想： 任取一个数，再把它倒过来，并把这两个数相加，然后把这个和数再倒过来，与原和数相加，重复此过程，一定能获得一个回数。例： 68 倒过来是 86
        68+86= 154，154+451= 605， 605+506=1111 (回数)
编程，输入任意整数，按上述方法产生一个回数，为简便起见，最多计算7步，看是否能得到一个回数。
要求：
主函数中接收键盘数据，显示该数与其倒数的和，输出每一步计算步骤。
子函数1，计算该数的倒数。
子函数2，验证和是否为回数，

关于输入
输入为int型

关于输出
换行输出每步计算过程（最多七步）
输出7步内是否得到一个回数（Y/N） */

int reversenum(int a){
    string s = to_string(a);
    reverse(s.begin(),s.end());
    return stoi(s);
}
bool ishuishu(int m){
    if (reversenum(m)==m) return true;
    return false;
}


int main() {
    int a;
    cin>>a;
    int T = 7;
    int m = a;
    int n = 0;
    int sum = 0;

    while(T--){ 
        n = reversenum(m);
        sum = m+n;
        cout<<m<<'+'<<n<<'='<<sum<<'\n';
        m = sum;

        if(ishuishu(sum)) {
            cout<<'Y'<<endl;
            break;
        }
    }
    if (!ishuishu(sum)) cout <<'N' <<endl;

    
    return 0;
}