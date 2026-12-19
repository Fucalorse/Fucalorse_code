#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int ask(int l,int r)
{
    cout<<'?'<<' '<<l<<' '<<r<<endl<<flush;
    int cnt;
    cin>>cnt;
    return cnt;
}

int n;

void solve()
{
    cin>>n;

    int total=ask(1,n);
    if(total==0) cout<<"! "<<"NO"<<endl<<flush;
    else
    {
        int preCnt=ask(1,total);
        if(preCnt==total) cout<<"! "<<"NO"<<endl<<flush;
        else cout<<"! "<<"YES"<<endl<<flush;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);

    int T=1;
    cin>>T;
    while(T--) solve();

    return 0;
}

//g++ test.cpp -O2 -o out && ./out < in.txt