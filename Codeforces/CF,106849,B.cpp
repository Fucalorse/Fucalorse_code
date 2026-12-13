#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

struct Bit
{
    private:
        int n;
        vector<LL>op;
    public:
        Bit(int _n):n(_n),op(_n+1,0LL){}

        void update(int pos,LL k)
        {
            for(int i=pos;i<=n;i+=i&-i)
                op[i]+=k;
        }

        LL query(int pos)
        {
            LL ans=0;
            for(int i=pos;i;i-=i&-i)
                ans+=op[i];
            return ans;
        }
};

int half(LL x,LL y)
{
    if(y>0||(x>0&&y==0)) return -1;
    return 1;
}

struct data_cat
{
    int id;
    LL x,y,weight;
    bool operator<(const data_cat& other)const
    {
        int ha=half(x,y),hb=half(other.x,other.y);
        if(ha!=hb) return ha<hb;
        LL val=x*other.y-y*other.x;
        return val>0;
    }
};

int n;
LL D;

auto print(const vector<data_cat>& op)
{
    for(auto &cur:op)
        cout<<cur.id<<' ';
    cout<<endl;
}

void solve()
{
    cin>>n>>D;
    
    vector<data_cat>a,b;
    for(int i=1;i<=n;i++)
    {
        LL x,y,val;
        cin>>x>>y>>val;
        a.push_back({i,x,y,val});
        b.push_back({i,x-D,y,val});
    }

    sort(a.begin(),a.end());
    sort(b.begin(),b.end());
    // print(a);
    // print(b);

    Bit fu(n);
    LL ans=0;
    vector<int>pos(n+1);
    for(int i=0;i<n;i++)
        pos[a[i].id]=i+1;

    for(auto it=b.begin();it!=b.end();++it)
    {
        ans+=it->weight*fu.query(pos[it->id]-1);
        fu.update(pos[it->id],it->weight);
    }

    cout<<ans<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);

    int T=1;
    // cin>>T;
    while(T--) solve();

    return 0;
}