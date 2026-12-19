#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,k;
int a[MAX],b[MAX];

void solve()
{
    cin>>n>>k;

    int cntA=0,cntB=0;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        if(a[i]&1) ++cntA;
    }

    for(int i=1;i<=n;i++)
    {
        cin>>b[i];
        if(b[i]&1) ++cntB;
    }

    if(cntA==cntB) cout<<"YES"<<endl;
    else if(cntA<cntB)
    {
        if(k&1) cout<<"YES"<<endl;
        else cout<<"NO"<<endl;
    }
    else
    {
        if(k&1) cout<<"NO"<<endl;
        else cout<<"YES"<<endl;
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