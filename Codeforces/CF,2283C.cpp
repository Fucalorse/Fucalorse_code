#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=18,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n;

void solve()
{
    cin>>n;

    int highBit=32-__builtin_clz(n);
    int cur=0;
    vector<int>d(n+1);
    for(int i=1;i<=n;i++)
        cur^=i;

    for(int bit=highBit;bit>=1;bit--)
        if((cur>>bit)%2==0)
        {
            int pre=1<<(bit-1),now=1<<bit;
            d[pre]=1;
            cur=cur^pre^now;
        }

    for(int i=1;i<=n;i++)
        cout<<d[i]<<' ';
    cout<<endl;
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