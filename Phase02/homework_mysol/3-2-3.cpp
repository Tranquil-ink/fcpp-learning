#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<int> v{};

int main() {
    int n;
    cin>>n;
    v.resize(n+1);
    v[0]=1;
    for(int i=1;i<=n;i++){
        
        if(i-1>=0) v[i]+=v[i-1];
        if(i-2>=0) v[i]+=v[i-2];
    }
    cout << v[n];

    
    return 0;
}