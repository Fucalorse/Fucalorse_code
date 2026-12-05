#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=2e5,G=3,MOD=1e9+7,INF=2e9;
const LL LINF=9e18;

int minp[MAX];
vector<int>primes;
void oula(int n)
{
    for(int i=2;i<=n;i++)
    {
        if(!minp[i])
        {
            minp[i]=i;
            primes.push_back(i);
        }
        for(auto &prime:primes)
        {
            if(1LL*i*prime>n) break;
            minp[i*prime]=prime;
            if(i%prime==0) break;
        }
    }
}

int n,c;
string s;

void solve()
{
    cin>>n>>c>>s;s=' '+s;

    if(s[1]!='1'||s[n]!='1')
    {
        cout<<-1<<endl;
        return;
    }

    auto split=[&](int num)->void
    {
        while(num!=1)
        {
            assert(num>1);
            assert(minp[num]>0);
            if(c%minp[num]==0) c/=minp[num];
            num/=minp[num];
        }
    };

    LL ans=1;
    for(int i=1;i<n;i++)
    {
        int base;
        if(s[i]=='1') base=2;
        else base=i-1;
        ans=ans*base%MOD;
        split(base);
    }

    if(c==1) cout<<-1<<endl;
    else cout<<ans<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);

    oula(LEN);
    int T=1;
    cin>>T;
    while(T--) solve();

    return 0;
}