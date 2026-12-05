#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

struct Segment
{
    private:
        struct node
        {
            LL sum,need;
        };

        struct Tree_node
        {
            int l,r,id;
        };

        int n,tot;
        vector<node>op;
        vector<Tree_node>rest;

        node merge(const node &left,const node &right)
        {
            LL sum=left.sum+right.sum;
            LL need=max(left.need,right.need-left.sum);
            return {sum,need};
        }

        void create(int l,int r,int id,LL *a)
        {
            if(l==r)
            {
                op[id]={a[l],a[l]};
                return;
            }

            int mid=(l+r)>>1,hl=id<<1,hr=id<<1|1;
            create(l,mid,hl,a);
            create(mid+1,r,hr,a);

            op[id]=merge(op[hl],op[hr]);
        }

        LL query(int l,int r,int id,const int &st,const int &ed)
        {
            if(r<st||l>ed) return 0LL;
            if(st<=l&&r<=ed)
            {
                rest[++tot]={l,r,id};
                return op[id].sum;
            }

            LL ans=0;
            int mid=(l+r)>>1,hl=id<<1,hr=id<<1|1;
            if(st<=mid) ans+=query(l,mid,hl,st,ed);
            if(mid<ed) ans+=query(mid+1,r,hr,st,ed);
            return ans;
        }
    public:
        Segment(int _n,LL *a)
        {
            tot=0;
            n=_n;
            op.assign((n+90)<<2,node{});
            rest.assign((n+90)<<2,Tree_node{});
            create(1,n,1,a);
        }

        void update(int pos)
        {
            vector<int>st;
            int l=1,r=n,id=1;
            while(l<r)
            {
                st.push_back(id);
                int mid=(l+r)>>1,hl=id<<1,hr=id<<1|1;
                if(pos<=mid)
                {
                    id=hl;
                    r=mid;
                }
                else
                {
                    id=hr;
                    l=mid+1;
                }
            }
            op[id]={0,-LINF};

            while(st.size())
            {
                int id=st.back();st.pop_back();
                int hl=id<<1,hr=id<<1|1;
                op[id]=merge(op[hl],op[hr]);
            }
        }

        LL get(int st,int ed) { return query(1,n,1,st,ed); }

        int find_first(int st,int ed,LL target)
        {
            if(st>ed) return -1;
            tot=0;
            query(1,n,1,st,ed);

            for(int i=1;i<=tot;i++)
            {
                auto [l,r,id]=rest[i];
                if(op[id].need<=target)
                {
                    target+=op[id].sum;
                    continue;
                }

                while(l<r)
                {
                    int mid=(l+r)>>1,hl=id<<1,hr=id<<1|1;
                    if(op[hl].need<=target)
                    {
                        target+=op[hl].sum;
                        id=hr;
                        l=mid+1;
                    }
                    else
                    {
                        id=hl;
                        r=mid;
                    }
                }

                if(l==ed)
                {
                    if(op[id].need>target) return l;
                    return -1;
                }

                return l;
            }

            return -1;
        }
};

int n;
LL a[MAX];
int p[MAX],fa[MAX];

int find(int x)
{
    if(x!=fa[x]) fa[x]=find(fa[x]);
    return fa[x];
}

void solve()
{
    cin>>n;

    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
        fa[i]=i;
    }
    for(int i=1;i<=n;i++)
        cin>>p[i];

    Segment fu(n,a);
    set<int>st={0,n+1};

    for(int cur=1;cur<=n;)
    {
        int nxt=fu.find_first(cur+1,n,a[cur]);
        if(nxt==-1) nxt=n+1;
        st.insert(cur);
        cur=nxt;
    }

    cout<<(int)st.size()-3<<' ';
    for(int i=1;i<n;i++)
    {
        auto it=st.lower_bound(p[i]);
        int L=*prev(it),R=*st.upper_bound(p[i]);
        fu.update(p[i]);
        fa[p[i]]=p[i]+1;
        if(*it==p[i]) st.erase(it);
        if(L==0)
        {
            L=find(1);
            st.insert(L);
        }

        for(int cur=L;cur<R;)
        {
            int nxt=fu.find_first(cur+1,R,a[cur]);
            if(nxt==-1) break;
            cur=nxt;
            st.insert(nxt);
        }

        cout<<(int)st.size()-3<<' ';
    }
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