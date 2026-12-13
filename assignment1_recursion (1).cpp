#include <iostream>
#include <vector>
using namespace std;

long long callsDigit=0, callsRead=0, callsMax=0, callsLinear=0, callsFast=0;
long long callsG=0, callsMystery=0, callsHanoi=0, callsSubsets=0, callsPrintSubset=0;

long long digitSum(long long n, int base) {
    ++callsDigit;
    if (n < base) return n;
    return n % base + digitSum(n / base, base);
}
void readArray(vector<long long>& a, int i) {
    ++callsRead;
    if (i == (int)a.size()) return;
    cin >> a[i];
    readArray(a, i+1);
}
long long maximum(const vector<long long>& a, int i) {
    ++callsMax;
    if (i == (int)a.size()-1) return a[i];
    long long rest=maximum(a,i+1);
    return a[i]>rest?a[i]:rest;
}
long long powerLinear(long long a,long long n,long long m) {
    ++callsLinear;
    if(n==0) return 1%m;
    return (long long)(((__int128)(a%m)*powerLinear(a,n-1,m))%m);
}
long long powerFast(long long a,long long n,long long m) {
    ++callsFast;
    if(n==0) return 1%m;
    long long half=powerFast(a,n/2,m);
    long long result=(long long)(((__int128)half*half)%m);
    if(n%2) result=(long long)(((__int128)result*(a%m))%m);
    return result;
}
long long G(long long n,long long p,long long q) {
    ++callsG;
    if(n==0) return p;
    if(n==1) return q;
    return G(n-1,p,q)+G(n-2,p,q);
}
void mystery(int n) {
    ++callsMystery;
    if(n<=0) return;
    cout<<n<<" ";
    mystery(n-2);
    cout<<n<<" ";
}
void hanoi(int n,char from,char aux,char to) {
    ++callsHanoi;
    if(n==0) return;
    hanoi(n-1,from,to,aux);
    cout<<"disk "<<n<<": "<<from<<" -> "<<to<<"\n";
    hanoi(n-1,aux,from,to);
}
void printSubset(const vector<int>& chosen,int i) {
    ++callsPrintSubset;
    if(i==(int)chosen.size()) return;
    cout<<chosen[i]<<(i+1==(int)chosen.size()?"":",");
    printSubset(chosen,i+1);
}
void enumerateSubsets(int n,int k,int next,vector<int>& chosen) {
    ++callsSubsets;
    if((int)chosen.size()==k) {
        cout<<"{";
        printSubset(chosen,0);
        cout<<"} ";
        return;
    }
    if(next>n || n-next+1<k-(int)chosen.size()) return;
    chosen.push_back(next);
    enumerateSubsets(n,k,next+1,chosen);
    chosen.pop_back();
    enumerateSubsets(n,k,next+1,chosen);
}
int main() {
    cout<<"Assignment 1 - Recursion (C++)\nChoose task (1-7): ";
    int task; if(!(cin>>task)) return 0;
    if(task==1) {
        long long n; int base; cout<<"Enter n and base: "; cin>>n>>base;
        if(n<0||base<2){cout<<"Use n >= 0 and base >= 2.\n";return 0;}
        cout<<"Digit sum = "<<digitSum(n,base)<<"\nCalls = "<<callsDigit<<"\n";
        callsDigit=0;
        cout<<"For x=1207, base 10: "<<digitSum(1207,10)<<"\n";
        callsDigit=0;
        cout<<"For x=1207, base 2: "<<digitSum(1207,2)<<"\nCalls = "<<callsDigit<<"\n";
    } else if(task==2) {
        int n; cout<<"Enter array size: ";cin>>n;
        if(n<=0){cout<<"Array size must be positive.\n";return 0;}
        vector<long long>a(n);cout<<"Enter array elements: ";readArray(a,0);
        cout<<"Maximum = "<<maximum(a,0)<<"\nMaximum calls = "<<callsMax<<"\nRead calls = "<<callsRead<<"\n";
    } else if(task==3) {
        long long a,n,m;cout<<"Enter a, n, m: ";cin>>a>>n>>m;
        if(n<0||m<=0){cout<<"Use n >= 0 and m > 0.\n";return 0;}
        cout<<"Result = "<<powerFast(a,n,m)<<"\nFast calls = "<<callsFast<<"\n";
        callsLinear=0;callsFast=0;powerLinear(3,10,1000);powerFast(3,10,1000);
        cout<<"n=10: linear "<<callsLinear<<", fast "<<callsFast<<"\n";
        callsLinear=0;callsFast=0;powerLinear(3,100,1000);powerFast(3,100,1000);
        cout<<"n=100: linear "<<callsLinear<<", fast "<<callsFast<<"\n";
        callsLinear=0;callsFast=0;powerLinear(3,1000,1000);powerFast(3,1000,1000);
        cout<<"n=1000: linear "<<callsLinear<<", fast "<<callsFast<<"\n";
        cout<<"For x=1207: 3^x mod 1000 = "<<powerFast(3,1207,1000)<<"\n";
        cout<<"Linear method at n=1000000 is likely to overflow the call stack because it has one million recursive levels.\n";
    } else if(task==4) {
        long long p,q,n;cout<<"Enter p, q, n: ";cin>>p>>q>>n;
        if(n<0){cout<<"Use n >= 0.\n";return 0;}
        cout<<"G(n) = "<<G(n,p,q)<<"\nCalls = "<<callsG<<"\n";
        callsG=0;cout<<"G(20), p=0, q=1: "<<G(20,0,1)<<"\n";
        callsG=0;cout<<"G(20), p=2, q=5: "<<G(20,2,5)<<"\n";
        callsG=0;G(5,0,1);cout<<"Calls n=5: "<<callsG<<"\n";
        callsG=0;G(10,0,1);cout<<"Calls n=10: "<<callsG<<"\n";
        callsG=0;G(15,0,1);cout<<"Calls n=15: "<<callsG<<"\n";
        callsG=0;G(20,0,1);cout<<"Calls n=20: "<<callsG<<"\n";
    } else if(task==5) {
        cout<<"Task 1 call chain for x=1207, base 10: 1207 -> 120 -> 12 -> 1\n";
        cout<<"mystery(v+3), v=7: ";mystery(10);
        cout<<"\nMystery calls = "<<callsMystery<<"\n";
    } else if(task==6) {
        int n;cout<<"Enter number of disks: ";cin>>n;
        if(n<0||n>20){cout<<"Use 0 <= n <= 20.\n";return 0;}
        hanoi(n,'A','B','C');
        cout<<"Moves = "<<((1LL<<n)-1)<<"\nHanoi calls = "<<callsHanoi<<"\n";
        cout<<"Move counts n=1..6: 1, 3, 7, 15, 31, 63\nDisk 3 moves for n=10: 128\n";
    } else if(task==7) {
        int n,k;cout<<"Enter n and k: ";cin>>n>>k;
        if(n<0||k<0||k>n){cout<<"Require 0 <= k <= n.\n";return 0;}
        vector<int>chosen;enumerateSubsets(n,k,1,chosen);
        cout<<"\nSubset-generation calls = "<<callsSubsets<<"\nPrint calls = "<<callsPrintSubset<<"\n";
        cout<<"Examples: (5,2)=29; (6,2)=41; (7,3)=111 calls.\n";
    } else cout<<"Task must be from 1 to 7.\n";
    return 0;
}
