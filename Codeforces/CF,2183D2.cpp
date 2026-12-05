#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n,problem_id=0;
int depth[MAX],f[MAX],col[MAX],max_depth,ans;

void dfs(int ch,int fa,vector<vector<int>>& op,vector<vector<int>>& adj)
{
    f[ch]=fa;
    depth[ch]=depth[fa]+1;
    op[depth[ch]].push_back(ch);
    ans=max(ans,(int)op[depth[ch]].size());
    max_depth=max(max_depth,depth[ch]);
    for(auto &to:adj[ch])
    {
        if(to==fa) continue;
        dfs(to,ch,op,adj);
    }
}

void solve()
{
    cin>>n;

    vector<vector<int>>adj(n+1);
    for(int i=1;i<n;i++)
    {
        int u,v;
        cin>>u>>v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    max_depth=ans=0;
    vector<vector<int>>op(n+1);
    dfs(1,0,op,adj);

    vector<int>deg(n+1,0);
    for(int i=1;i<=n;i++)
    {
        deg[i]=(int)adj[i].size();
        if(f[i]) --deg[i];
        ans=max(ans,deg[i]+1);
    }

    // for(auto &cur:op[3])
    //     cout<<cur<<' '<<f[cur]<<endl;
    // cout<<endl;

    vector<int>has_colored(n+1,0);
    vector<vector<int>>operation(ans+1);
    for(int timer=1;timer<=max_depth;timer++)
    {
        vector<int>rest;
        for(auto &cur:op[timer])
            if(col[f[cur]])
            {
                if(has_colored[col[f[cur]]]!=timer)
                {
                    has_colored[col[f[cur]]]=timer;
                    rest.push_back(f[cur]);
                }
            }

        if((int)rest.size()==1)
        {
            int cnt=1;
            for(auto &cur:op[timer])
            {
                if(cnt==col[f[cur]]) cnt++;
                col[cur]=cnt++;
                operation[col[cur]].push_back(cur);
            }
        }
        else
        {
            int cnt=1,belong=0;
            for(auto &cur:op[timer])
            {
                if(deg[f[cur]]==1)
                {
                    col[cur]=col[rest[(belong+1)%(int)rest.size()]];
                    ++belong;
                }
                else
                {
                    while(has_colored[cnt]==timer) ++cnt;
                    col[cur]=cnt++;
                    --deg[f[cur]];
                }
                // if(col[cur]>ans) printf("%d\n",timer);
                // assert(col[cur]<=ans);
                operation[col[cur]].push_back(cur);
            }
        }
    }

    // cout<<"[-----"<<++problem_id<<"-----]"<<endl;
    cout<<ans<<endl;
    for(int i=1;i<=ans;i++)
    {
        cout<<operation[i].size()<<' ';
        for(auto &cur:operation[i])
            cout<<cur<<' ';
        cout<<endl;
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