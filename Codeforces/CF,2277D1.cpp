#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=60,G=3,MOD=998244353,INF=2e9;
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

LL l,r;

LL cal(int k) { return (1LL<<k)-2; }

void solve()
{
    cin>>l>>r;
    if(l==0) l++;

    LL ans=0;
    for(LL cur=l;cur<=r;cur++)
    {
        LL rest=cur-1,step=0,minn=LINF;
        for(int k=LEN;k>=1;k--)
        {
            LL nrest=rest-cal(k),nstep=step+k+1;
            if(nrest<=0) minn=min(minn,nstep+llabs(nrest)-1);
            else
            {
                rest=nrest;
                step=nstep;
            }
        }

        ans=(ans+minn)%MOD;
    }

    cout<<ans<<endl;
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