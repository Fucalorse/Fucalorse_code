#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=1e9+7,INF=2e9;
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

int n,c;
string s;

void solve()
{
    cin>>n>>c>>s;s=' '+s;

    if(s[1]=='0'||s[n]=='0')
    {
        cout<<-1<<endl;
        return;
    }

    s[1]=s[n]='1';
    if(s[2]=='?') s[2]='0';

    LL ans=1;
    for(int i=1;i<n;i++)
    {
        int base=1;
        if(s[i]=='1'||(s[i]=='?'&&(i-1)%2==0)) base=2;
        if(s[i]=='0') base=i-1;
        ans=ans*base%MOD;
        c/=__gcd(c,base);
    }

    // cout<<c<<" "<<ans<<endl;
    if(c==1) cout<<-1<<endl;
    else
    {
        int total=0;
        for(int i=1;i<=n;i++)
            if(s[i]=='?'&&(i-1)%2==1) ++total;

        if((c&(c-1))!=0) cout<<ans*qpow(2,total)%MOD<<endl;
        else
        {
            int del=30-__builtin_clz(c);
            for(int i=n;i>=1;i--)
                if(s[i]=='?'&&(i-1)%2==1)
                {
                    if(del)
                    {
                        ans=ans*2%MOD;
                        --del;
                    }
                    else ans=ans*(i-1)%MOD;
                }
            cout<<ans<<endl;
        }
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