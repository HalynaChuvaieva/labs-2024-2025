#include <iostream>
using namespace std;
int main(){
    long long int n;
    cin>>n;
    bool first = true;
    for(long long int i=2; i<=n; i++){
        if(i*i>n) i=n;
        while(n%i==0){
            if(first){
                cout<<i;
                first=false;
            }
            else{
                cout<<"*"<<i;
            }
            n/=i;
        }
    }
    cout<<endl;
    return 0;
}