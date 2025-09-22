#include <cmath>
#include <iostream>
using namespace std;
void fill(int*a, int N){
    for(int i=0; i<N; i++){
        a[i]=rand() % 100;
    }   
}
void perimetr(int*x, int*y, int*z, int N){
    for(int i=0; i<N; i++){
        double side1 = sqrt(pow(x[i+1]-x[i],2)+pow(y[i+1]-y[i],2)+pow(z[i+1]-z[i],2));
        double side2 = sqrt(pow(x[i+2]-x[i+1],2)+pow(y[i+2]-y[i+1],2)+pow(z[i+2]-z[i+1],2));
        double side3 = sqrt(pow(x[i+2]-x[i],2)+pow(y[i+2]-y[i],2)+pow(z[i+2]-z[i],2));
        double p = side1+side2+side3;
        cout<<p<<endl;
    }
int main() {
    int N=9;
    int*x = new int[N];
    int*y = new int[N];
    int*z = new int[N];
    fill(x,N);
    fill(y,N);
    fill(z,N);
    for (int i=0; i<N; i++){
        cout<<"Трикутник "<<i+1<<": ("<<x[i]<<","<<y[i]<<","<<z[i]<<"), ("<<x[i+1]<<","<<y[i+1]<<","<<z[i+1]<<"),("<<x[i+2]<<","<<y[i+2]<<","<<z[i+2]<<")"<<endl;
    }
    for (int i=0; i<N; i++){
        cout<<"Периметр трикутника"<<i+1<<":  "<<perimetr(x,y,z,N)<<endl;
        }
    return 0;
}