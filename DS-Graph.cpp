#include <iostream>
#include <unordered_map>
#include <list>
#include <set>
#include <stack>
#include <queue>
using namespace std;

template <typename T> //graph can be of any type : int/char/float we just have to mention in it main() as graph<int/char/float> while initializing.

class graph{

    public:
        unordered_map<T, list<T>> adj;

        void addEdge(T u, T v, bool direction){
            adj[u].push_back(v);
            if(direction==0){
                adj[v].push_back(u);
            }
        }
        void printAdjList(){
            for(auto i : adj){
                cout << i.first << "->";
                for(auto j : i.second){
                    cout << j << ",";
                }
                cout << endl;
            }
        }
};


// The below function prepares an adjacency list for a vector of pair<int, int>; this vector basically contains elements of the form {u, v} which denotes u is connected to v and vice versa
void PrepareAdjList(unordered_map<int,/*set*/list<int>> &AdjList, vector<pair<int,int>> &edges){
    for(int i = 0; i < edges.size(); i++){
        int u = edges[i].first;
        int v = edges[i].second;
        AdjList[u].push_back(v); //AdjList[u].insert(v)
        AdjList[v].push_back(u); //AdjList[v].insert(u)
    }
}
// The above implementation can be done using either list or set, if list is used then duplicate edges are possible which is not the case in using set; however set.insert() is slightly slower than list.push_back() which is O(1) time complexity.

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void bfs(unordered_map<int,/*set*/list<int>> &AdjList,unordered_map<int,bool> &visited,vector<int> &ans,int node){
    queue<int> q; // S.C  = O(n)
    q.push(node);
    visited[node] = 1;

    while(!q.empty()){
        int frontNode = q.front();
        q.pop();
        ans.push_back(frontNode);
        for(auto i : AdjList[frontNode]){//this is for an entire connected component //T.C = O(2e) ~ O(e)
            if(!visited[i]){
                q.push(i);
                visited[i] = 1;
            }
        }
    }
}

vector<int> BreadthFirstSearch(int vertex, vector<pair<int,int>> edges){
    unordered_map<int,/*set*/list<int>> AdjList;// S.C = O(n+e)
    vector<int> ans; // S.C = O(n)
    unordered_map<int,bool> visited;// S.C = O(n)

    PrepareAdjList(AdjList, edges);
    
    for(int i = 0; i < vertex; i++){ // the reason we had to create a for loop is to account for disconnected components // T.C = O(n)
        if(!visited[i]){
            bfs(AdjList, visited, ans,i);
        }
    }// if it is given a connected graph, then a single function call is enough i.e. bfs(AdjList, visited, ans, 0)
    return ans;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void dfs_iterative(unordered_map<int, list<int>> &adj, unordered_map<int, bool> &visited, vector<int> &ans, int startNode) {
    stack<int> s;
    s.push(startNode);
    visited[startNode] = true;

    while (!s.empty()) {
        int frontNode = s.top();
        s.pop();
        ans.push_back(frontNode);

        for (auto i : adj[frontNode]) {
            if (!visited[i]) {
                s.push(i);
                visited[i] = true;
            }
        }
    }
}

vector<int> DepthFirstSearchFlat(int v, int e, vector<vector<int>> &edges) {
    unordered_map<int, list<int>> adj;
    for (int i = 0; i < edges.size(); i++) {
        int u = edges[i][0];
        int v_node = edges[i][1];
        adj[u].push_back(v_node);
        adj[v_node].push_back(u); 
    }
    vector<int> ans; 
    unordered_map<int, bool> visited;
    
    for (int i = 0; i < v; i++) {
        if (!visited[i]) {
            dfs_iterative(adj, visited, ans, i);
        }
    }
    return ans;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void dfs_recursive(int node, unordered_map<int,bool>& visited, unordered_map<int, list<int>>& adj, vector<int>& component){
    component.push_back(node);
    visited[node] = true;

    for(auto i : adj[node]){//this is for an entire connected component
        if(!visited[i]){
            dfs_recursive(i, visited, adj, component);
        }
    }
}

vector<vector<int>> DepthFirstSearch(int v, int e, vector<vector<int>> & edges){
    unordered_map<int,list<int>> adj;
    for(int i = 0; i < edges.size(); i++){
        int u = edges[i][0];
        int v_node = edges[i][1];
        adj[u].push_back(v);
        adj[v_node].push_back(u);
    }

    vector<vector<int>> ans;
    unordered_map<int,bool> visited;
    
    for(int i = 0; i < v; i++){// the reason we had to create a for loop is to account for disconnected components
        if(!visited[i]){
            vector<int> component;
            dfs_recursive(i, visited, adj, component);
            ans.push_back(component);
        }
    }
    return ans;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool IsCyclicBFS(int src, unordered_map<int, bool> &visited, unordered_map<int, list<int>> adj){
    unordered_map<int, int> parent;
    parent[src] = -1;
    visited[src] = 1;
    queue<int>q;
    q.push(src);
    while(!q.empty()){
        int front = q.front();
        q.pop();
        for(auto neighbour : adj[front]){//this is for an entire connected component
            if(visited[neighbour] == true && neighbour != parent[front]){
                return true;
            }
            else if(!visited[neighbour]){
                q.push(neighbour);
                visited[neighbour] = 1;
                parent[neighbour] = front;
            }
        }
    }
    return false;
}

string CycleDetectionInUndirectedGraphUsingBFS(vector<vector<int>>&edges, int numnodes, int numedges){
    unordered_map<int, list<int>> adj;
    for(int i = 0; i < numedges ; i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    unordered_map<int, bool> visited;
    for(int i = 0; i < numnodes; i++){ // the reason we had to create a for loop is to account for disconnected components
        if(!visited[i]){
            bool ans = IsCyclicBFS(i, visited, adj);
            if(ans==1){
                return "Yes";
            }
        }
    }
    return "No";
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool IsCyclicDFS(int node, int parent, unordered_map<int, bool> &visited, unordered_map<int, list<int>> adj){
    visited[node] = true;
    for(auto neighbour : adj[node]){
        if(!visited[neighbour]){//this is for an entire connected component
            bool cycleDetected = IsCyclicDFS(neighbour, node, visited, adj);
            if(cycleDetected){
                return true;
            }
        }
        else if(neighbour != parent){
            return true;
        }
    }
    return false;
}

string CycleDetectionInUndirectedGraphUsingDFS(vector<vector<int>>&edges, int numnodes, int numedges){
    unordered_map<int, list<int>> adj;
    for(int i = 0; i < numedges ; i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    unordered_map<int, bool> visited;
    for(int i = 0; i < numnodes; i++){// the reason we had to create a for loop is to account for disconnected components
        if(!visited[i]){
            bool ans = IsCyclicDFS(i,-1 ,visited, adj);
            if(ans==1){
                return "Yes";
            }
        }
    }
    return "No";
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool checkCycleDFS(int node, unordered_map<int,bool> &visited, unordered_map<int,bool>&dfsVisited, unordered_map<int,list<int>>&adj){
    visited[node] = true;
    dfsVisited[node] = true;
    for(auto neighbour : adj[node]){//this is for an entire connected component
        if(!visited[neighbour]){
            bool cycleDetected = checkCycleDFS(neighbour, visited, dfsVisited, adj);
            if(cycleDetected){
                return true;
            }
        }
        else if(dfsVisited[neighbour]){
            return true;
        }
    }
    dfsVisited[node] = false;
    return false;
}

int DetectCycleInDirectedGraph(int n, vector<pair<int,int>> &edges){
    unordered_map<int,list<int>>adj;
    for(int i = 0; i < edges.size(); i++){
        int u = edges[i].first;
        int v = edges[i].second;
        adj[u].push_back(v);
    }
    unordered_map<int,bool> visited;
    unordered_map<int,bool> dfsVisited;
    for(int i = 1; i <=n; i++){// the reason we had to create a for loop is to account for disconnected components
        if(!visited[i]){
            bool cycleFound = checkCycleDFS(i, visited, dfsVisited, adj);
            if(cycleFound){
                return 1;
            }
        }
    }
    return 0;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Topological sort only exists for Directed Graph and not for Undirected Graph
void dfsTopSort(int node, unordered_map<int,bool> &visited,stack<int>&s, unordered_map<int,list<int>> &adj){
    visited[node] = 1;
    for(auto neighbour : adj[node]){
        if(!visited[neighbour]){
            dfsTopSort(neighbour, visited,s, adj);
        }
    }
    s.push(node);
}

vector<int> TopologicalSort(vector<vector<int>> &edges, int v, int e){
    unordered_map<int,list<int>> adj;
    for(int i = 0; i < e; i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);

    }
    unordered_map<int,bool> visited;
    stack<int>s;
    for(int i = 1; i < v; i++){
        if(!visited[i]){
            dfsTopSort(i,visited,s,adj);
        }
    }
    vector<int> ans;
    while(!s.empty()){
        ans.push_back(s.top());
        s.pop();
    }
    return ans;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

vector<int> TopologicalSortKahn(vector<vector<int>> &edges, int v, int e){
    unordered_map<int,list<int>> adj;
    for(int i = 0; i < e; i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);

    }
    vector<int> indegree(v, 0);
    for(auto i : adj){
        for(auto j : i.second){
            indegree[j]++;
        }
    }
    queue<int>q;
    for(int i = 0; i < v; i++){
        if(indegree[i]==0){
            q.push(i);
        }
    }
    vector<int> ans;
    while(!q.empty()){
        int front = q.front();
        q.pop();
        ans.push_back(front);
        for(auto neighbour : adj[front]){
            indegree[neighbour]--;
            if(indegree[neighbour]==0){
                q.push(neighbour);
            }
        }
    }
    return ans;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool DetectCycleDirectedKahn(int n, vector<pair<int,int>>&edges){
    unordered_map<int,list<int>> adj;
    for(int i = 0; i < edges.size(); i++){
        int u = edges[i].first;
        int v = edges[i].second;
        adj[u].push_back(v);

    }
    vector<int> indegree(n);
    for(auto i : adj){
        for(auto j : i.second){
            indegree[j]++;
        }
    }
    queue<int>q;
    for(int i = 0; i < n; i++){
        if(indegree[i]==0){
            q.push(i);
        }
    }
    int count = 0;
    while(!q.empty()){
        int front = q.front();
        q.pop();
        count++;
        for(auto neighbour : adj[front]){
            indegree[neighbour]--;
            if(indegree[neighbour]==0){
                q.push(neighbour);
            }
        }
    }
    if(count == n){
        return false;
    }
    else{
        return true;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// find shortest path b/w src node to tgt node by returning a vector denoting the steps sequence
vector<int> ShortestPathUndirectedConnectedGraph(vector<pair<int,int>>edges, int src, int tgt){
    // creating adjacency list
    unordered_map<int,list<int>> adj;
    for(int i = 0; i < edges.size(); i++){
        int u = edges[i].first;
        int v = edges[i].second;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    unordered_map<int,bool> visited;
    unordered_map<int,int> parent;
    // creating parent array
    queue<int> q;
    q.push(src);
    visited[src] = true;
    parent[src] = -1;
    while(!q.empty()){
        int front = q.front();
        q.pop();
        for(auto i: adj[front]){
            if(!visited[i]){
                visited[i] = true;
                parent[i] = front;
                q.push(i);
            }
        }
    }
    // hopping on the parent array until we reach source node (going opposite direction from tgt node to src node)
    vector<int> ans;
    int currNode = tgt;
    ans.push_back(tgt);
    while(currNode!=src){
        currNode = parent[currNode];
        ans.push_back(currNode);
    }
    reverse(ans.begin(),ans.end()); // reversing the stored array to get the path from src node to tgt node
    return ans;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class WeightedGraph {
public:
    unordered_map<int, list<pair<int, int>>> adj;

    void AddEdge(int u, int v, int weight) {
        adj[u].push_back({v, weight});
    }
    // create topological sort array
    void dfs(int node, unordered_map<int, bool>& visited, stack<int>& topo) {
        visited[node] = true;
        for (auto neighbour : adj[node]) {
            if (!visited[neighbour.first]) {
                dfs(neighbour.first, visited, topo);
            }
        }
        topo.push(node);
    }
    // the below function prints the length of the shortest weighted distance from source node to each of the other nodes
    void GetShortestPathDAG(int src, int n, stack<int> &topo) {
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;
        while (!topo.empty()) {
            int top = topo.top();
            topo.pop();
            if (dist[top] != INT_MAX) {
                for (auto i : adj[top]) {
                    if (dist[top] + i.second < dist[i.first]) {
                        dist[i.first] = dist[top] + i.second;
                    }
                }
            }
        }
        for (int i = 0; i < n; i++) {
            if (dist[i] == INT_MAX) cout << "INF ";
            else cout << dist[i] << " ";
        }
        cout << endl;
    }
};


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// shortest distance from source node to each of the other nodes for an undirected/directed weighted acyclic/cyclic graphs however the weights have to be positive
    vector<int> DijkstraUsingSET(vector<vector<int>> &vec, int vertices, int edges, int source){
        unordered_map<int, list<pair<int,int>>> adj;
        for(int i = 0; i < edges; i++){
            int u = vec[i][0];
            int v = vec[i][1];
            int w = vec[i][2];
            adj[u].push_back(make_pair(v,w));
            adj[v].push_back(make_pair(u,w));
        }
        vector<int> dist(vertices, INT_MAX);
        set<pair<int, int>> st;
        dist[source] = 0;
        st.insert(make_pair(0,source));
        while(!st.empty()){
            auto top = *(st.begin()); // chooses the min distance pair (that's why we made a set and not a queue)
            int nodeDistance = top.first;
            int topNode = top.second;
            st.erase(st.begin());
            for(auto neighbour : adj[topNode]){
                if(nodeDistance + neighbour.second < dist[neighbour.first]){
                    auto record = st.find(make_pair(dist[neighbour.first],neighbour.first));
                    // overwriting is not possible in set, so have to erase the old record and then make a new one
                    if(record != st.end()){
                        st.erase(record);
                    }
                    dist[neighbour.first] = nodeDistance + neighbour.second;
                    st.insert(make_pair(dist[neighbour.first], neighbour.first));
                }
            }
        }
        return dist;
    }

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    vector<int> DijkstraUsingMinHeap(vector<vector<int>>& vec, int vertices, int edges, int source){
        unordered_map<int, list<pair<int, int>>> adj;
        for(int i = 0; i < edges; i++){
            int u = vec[i][0];
            int v = vec[i][1];
            int w = vec[i][2];
            adj[u].push_back(make_pair(v, w));
            adj[v].push_back(make_pair(u, w));
        }
        vector<int> dist(vertices, INT_MAX);
        priority_queue<pair<int, int>, vector<pair<int, int>, greater<pair<int, int>>>> minHeap;
        dist[source] = 0;
        minHeap.push(make_pair(0, source));
        while(!minHeap.empty()){
            auto top = minHeap.top();
            int nodeDistance = top.first;
            int topNode = top.second;
            minHeap.pop();
            if(nodeDistance > dist[topNode]){
                continue;
            }
            for(auto neighbour : adj[topNode]){
                if(nodeDistance + neighbour.second < dist[neighbour.first]){
                    dist[neighbour.first] = nodeDistance + neighbour.second;
                    minHeap.push(make_pair(dist[neighbour.first], neighbour.first));
                }
            }
        }
        return dist;
    }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Minimum Spanning Tree using Prim's Algo
    vector<pair<pair<int, int>, int>> calculatePrimMST(int nnodes, vector<pair<pair<int, int>, int>>& edges){
        unordered_map<int, list<pair<int, int>>> adj;
        for(int i = 0; i < edges.size(); i++){
            int u = edges[i].first.first;
            int v = edges[i].first.second;
            int w = edges[i].second;    
            adj[u].push_back(make_pair(v, w));
            adj[v].push_back(make_pair(u, w));   
        }
        vector<int> key(nnodes+1, INT_MAX);
        vector<bool> mst(nnodes+1, false);
        vector<int> parent(nnodes+1, -1);
        key[1] = 0;
        parent[1] = -1;
        for(int i = 1; i < nnodes; i++){
            int mini = INT_MAX;
            int u = -1;
            for(int v = 1; v <= nnodes; v++){
                if(mst[v] == false && key[v] < mini){
                    u = v;
                    mini = key[v];
                }
            }
            if(u == -1) break;
            mst[u] = true;
            for(auto it : adj[u]){
                int v = it.first;
                int w = it.second;
                if(mst[v] == false && w < key[v]){
                    parent[v] = u;
                    key[v] = w;
                }
            }
        }
        vector<pair<pair<int, int>, int>> result;
        for(int i = 2; i <= nnodes; i++){
            if(parent[i] != -1){
                result.push_back({{parent[i], i}, key[i]});
            }
        }
        return result;
    }

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Minimum Spanning Tree using Kruskal's Algo
# include <algorithm>
# include <unordered_map>
    void makeSet(vector<int>& parent, vector<int>& rank, int n){
        // initialization
        for(int i = 0; i < n; i++){
            parent[i] = i;
            rank[i] = 0;
        }
    }
    int findParent(vector<int>& parent, int node){
        if(parent[node] == node){
            return node;
        }
        return parent[node] = findParent(parent, parent[node]); // path compression logic
    }
    void unionSet(int u, int v, vector<int>& parent, vector<int>& rank){
        // union by rank
        u = findParent(parent, u);
        v = findParent(parent, v);
        if(rank[u] < rank[v]){
            parent[u] = v;
        }
        else if(rank[v] < rank[u]){
            parent[v] = u;
        }
        else{
            parent[v] = u;
            rank[u]++;
        }
    }
    bool cmp(vector<int>& a, vector<int>& b){
        // custom comparator based on weight
        return a[2] < b[2];
    }
    int minimumSpanningTree(vector<vector<int>> & edges, int n){
        sort(edges.begin(), edges.end(), cmp);
        vector<int> parent(n);
        vector<int> rank(n);
        makeSet(parent, rank, n);
        int minWeight = 0;
        for(int i = 0; i < edges.size(); i++){
            int u = findParent(parent, edges[i][0]);
            int v = findParent(parent, edges[i][1]);
            int wt = edges[i][2];
            if(u != v){
                minWeight += wt;
                unionSet(u, v, parent, rank);
            }
        }
        return minWeight;
    }

//////////////////////////////////////////////////////////////////////////////////////////////////////////////
// find bridge in graph    
    void dfs(int node, int parent, int& timer, vector<int>& disc, vector<int>& low, vector<vector<int>>& result, unordered_map<int, list<int>>& adj, unordered_map<int, bool>& vis){
        vis[node] = true;
        disc[node] = low[node] = timer++;
        for(auto nbr : adj[node]){
            if(nbr == parent){
                continue;
            }
            if(!vis[nbr]){
                dfs(nbr, node, timer, disc, low, result, adj, vis);
                low[node] = min(low[node], low[nbr]);
                if(low[nbr] > disc[node]){
                    vector<int> ans;
                    ans.push_back(node);
                    ans.push_back(nbr);
                    result.push_back(ans);
                }
            }
            else{
                low[node] = min(low[node], disc[nbr]);
            }
        }
    }
    vector<vector<int>> findBridges(vector<vector<int>>& edges, int v, int e){
        unordered_map<int, list<int>> adj;
        for(int i = 0; i < edges.size(); i++){
            int u = edges[i][0];
            int v = edges[i][1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        int timer = 0;
        vector<int> disc(v, -1);
        vector<int> low(v, -1);
        int parent = -1;
        unordered_map<int, bool> vis;
        vector<vector<int>> result;
        for(int i = 0; i < v; i++){
            if(!vis[i]){
                dfs(i, parent, timer, disc, low, result, adj, vis);
            }
        }
        return result;
    }

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// find articulation points
    void dfs(int node, int parent, vector<int>& disc, vector<int>& low, unordered_map<int, bool>& vis, unordered_map<int, list<int>>& adj, vector<int>& ap, int& timer){
        vis[node] = true;
        disc[node] = low[node] = timer++;
        int child = 0;
        for(auto nbr : adj[node]){
            if(nbr == parent){
                continue;
            }
            if(!vis[nbr]){
                dfs(nbr, node, disc, low, vis, adj, ap, timer);
                low[node] = min(low[node], low[nbr]);
                if(low[nbr] >= disc[node] && parent != -1){
                    ap[node] = true;
                }
                child++;
            }
            else{
                low[node] = min(low[node], disc[nbr]);
            }
        }
        if(parent == -1 && child > 1){
            ap[node] = 1;
        }
    }
    void findAP(int n, int e, vector<pair<int, int>> edges){
        unordered_map<int, list<int>> adj;
        for(int i = 0; i < edges.size(); i++){
            int u = edges[i].first;
            int v = edges[i].second;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        int timer = 0;
        vector<int> disc(n, -1);
        vector<int> low(n, -1);
        unordered_map<int, bool> vis;
        vector<int> ap(n, 0);
        for(int i = 0 ;i < n; i++){
            if(!vis[i]){
                dfs(i, -1, disc, low, vis, adj, ap, timer);
            }
        }
        for(int i = 0; i < n; i++){
            if(ap[i] != 0){
                cout << i << " ";
            }
        }
        cout << "\n";
    }

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Kosaraju Algo for Strongly Connected components
    void dfs(int node, unordered_map<int, bool>& vis, stack<int>& s, unordered_map<int, list<int>>& adj){
        vis[node] = true;
        for(auto nbr : adj[node]){
            if(!vis[nbr]){
                dfs(nbr, vis, s, adj);
            }
        }
        s.push(node); // topological sort
    }
    void revdfs(int node, unordered_map<int, bool>& vis, unordered_map<int, list<int>>& transpose){
        vis[node] = true;
        for(auto nbr : transpose[node]){
            if(!vis[nbr]){
                revdfs(nbr, vis, transpose);
            }
        }
    }
    int stronglyConnectedComponents(int v, vector<vector<int>>& edges){
        unordered_map<int, list<int>> adj;
        for(int i = 0; i< edges.size(); i++){
            int u = edges[i][0];
            int v = edges[i][1];
            adj[u].push_back(v); // directed graph only
        }
        stack<int>s;
        unordered_map<int, bool> vis;
        for(int i = 0; i < v; i++){
            if(!vis[i]){
                dfs(i, vis, s, adj);
            }
        }
        unordered_map<int, list<int>> transpose;
        for(int i = 0; i < v; i++){
            vis[i] = 0;
            for(auto nbr : adj[i]){
                transpose[nbr].push_back(i);
            }
        }
        int count = 0;
        while(!s.empty()){
            int top = s.top();
            s.pop();
            if(!vis[top]){
                count++;
                revdfs(top, vis, transpose);
            }
        }
        return count;
    }

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Bellman Ford Algorithm for shortest distance between connected nodes or detection of negative cycle in graph
    int bellmanFord(int n, int e, int src, int dest, vector<vector<int>>& edges){
        vector<int> dist(n+1, INT_MAX);
        dist[src] = 0;
        for(int i = 1; i < n; i++){// We know N-1 runs are enough because of a fundamental rule of graph theory: the longest possible "shortest path" in a graph with N vertices can contain at most N-1 edges
            for(int j = 0; j < e; j++){
                int u = edges[j][0];
                int v = edges[j][1];
                int w = edges[j][2];
                if(dist[u] != INT_MAX && dist[u] + w < dist[v]){
                    dist[v] = dist[u] + w;
                }
            }
        }
        // checking for -ve weights
        bool flag = 0;
        for(int j = 0; j < e; j++){
            int u = edges[j][0];
            int v = edges[j][1];
            int w = edges[j][2];
            if(dist[u] != INT_MAX && dist[u] + w < dist[v]){
                flag = 1;
                break;
            }
        }
        if(flag == 0){
            return dist[dest];
        }
        else{
            return -1; // -ve weight is present
        }
    }