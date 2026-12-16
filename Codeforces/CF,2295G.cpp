#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e7+90,LEN=1e7,G=3,MOD=1e9+7,INF=2e9;
const LL LINF=9e18;

LL qpow(LL a,LL p)
{
    LL ans=1;
    while(p)
    {
        if(p&1) ans=ans*a%MOD;
        a=a*a%MOD;
        p>>=1;
    }
    return ans;
}

int minp[MAX],phi[MAX];
vector<int>primes;
void oula(int n)
{
    phi[1]=1;
    for(int i=2;i<=n;i++)
    {
        if(!minp[i])
        {
            minp[i]=i;
            primes.push_back(i);
            phi[i]=i-1;
        }
        for(auto &j:primes)
        {
            if(1LL*i*j>n) break;
            minp[i*j]=j;
            if(i%j!=0) phi[i*j]=phi[i]*(j-1);
            else
            {
                phi[i*j]=phi[i]*j;
                break;
            }
        }
    }
}

int n;

void solve()
{
    cin>>n;

    LL ans=0;
    for(int d=1;d<=2*n;d++)
    {
        if(d&1)
        {
            LL now=qpow(n/d,3)*phi[d]%MOD;
            ans=(ans+now)%MOD;
        }
        else
        {
            int target=(n-d/2)/d+1;
            LL now=(qpow(n/d,3)+qpow(target,3))%MOD*phi[d]%MOD;
            ans=(ans+now)%MOD;
        }
    }

    cout<<ans<<endl;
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