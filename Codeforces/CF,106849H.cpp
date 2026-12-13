#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

struct discrete
{
    private:
        vector<LL>num;
    public:
        void add(LL n) { num.push_back(n); }

        void create()
        {
            sort(num.begin(),num.end());
            num.erase(unique(num.begin(),num.end()),num.end());
        }

        int lower_rank(LL n) { return lower_bound(num.begin(),num.end(),n)-num.begin()+1; }
        int upper_rank(LL n) { return upper_bound(num.begin(),num.end(),n)-num.begin(); }

        int size() { return (int)num.size(); }
};

struct Segment
{
    private:
        struct node
        {
            int l,r;
            int cnt;
            node()
            {
                l=r=0;
                cnt=0;
            }
        };

        int n;
        vector<LL>value;
        vector<int>root;
        vector<node>op;

        int dfs(int pre,int l,int r,const int &x)
        {
            int cur=(int)op.size();
            op.push_back(op[pre]);
            op[cur].cnt++;
            if(l==r) return cur;

            int mid=(l+r)>>1;
            if(x<=mid) op[cur].l=dfs(op[pre].l,l,mid,x);
            else op[cur].r=dfs(op[pre].r,mid+1,r,x);

            return cur;
        }

        int query(int pre,int cur,int l,int r,const int &st,const int &ed)
        {
            if(r<st||l>ed) return 0;
            if(st<=l&&r<=ed) return op[cur].cnt-op[pre].cnt;

            int mid=(l+r)>>1;
            return query(op[pre].l,op[cur].l,l,mid,st,ed)+query(op[pre].r,op[cur].r,mid+1,r,st,ed);
        }
    public:
        Segment(int _n)
        {
            n=_n;
            root.push_back(0);
            op.emplace_back();
        }

        void update(LL timer,const vector<int>&a)
        {
            int pre=(int)root.size()-1,cur=(int)root.size();
            value.push_back(timer);
            root.push_back(0);
            root[cur]=root[pre];
            
            for(const auto &x:a)
                root[cur]=dfs(root[cur],1,n,x);
        }

        int get(LL timer,int x)
        {
            int pos=upper_bound(value.begin(),value.end(),timer)-value.begin();
            return query(root[0],root[pos],1,n,x,n);
        }
};

struct data_tree
{
    LL Y,H;
    bool operator<(const data_tree &other)const { return Y<other.Y; }
}op[MAX];

int n,q;

void solve()
{
    cin>>n;

    LL maxn=0;
    discrete dis;
    for(int i=1;i<=n;i++)
    {
        cin>>op[i].Y>>op[i].H;
        dis.add(op[i].H-op[i].Y);
        maxn=max(maxn,op[i].Y);
    }

    dis.create();
    sort(op+1,op+n+1);
    Segment fu(dis.size());

    for(int l=1,r=l;l<=n;l=r)
    {
        while(r<=n&&op[l].Y==op[r].Y) ++r;

        vector<int>a;
        for(int i=l;i<r;i++)
            a.push_back(dis.lower_rank(op[i].H-op[i].Y));
        fu.update(op[l].Y,a);
    }

    cin>>q;
    while(q--)
    {
        int K;
        LL V;
        cin>>K>>V;

        LL l=1,r=max(maxn,V)+1e9;
        while(l<=r)
        {
            LL mid=(l+r)>>1;
            int x=dis.lower_rank(V-mid);
            if(fu.get(mid,x)>=K) r=mid-1;
            else l=mid+1;
        }

        cout<<l<<endl;
    }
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