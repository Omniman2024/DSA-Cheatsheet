#include <iostream>
#include <unordered_map>
#include <list>
//#include <set>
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

void PrepareAdjList(unordered_map<int,/*set*/list<int>> &AdjList, vector<pair<int,int>> 
    &edges){
        for(int i = 0; i < edges.size(); i++){
            int u = edges[i].first;
            int v = edges[i].second;

            AdjList[u].push_back(v); //AdjList[u].insert(v)
            AdjList[v].push_back(u); //AdjList[v].insert(u)
        }
    }

void bfs(unordered_map<int,/*set*/list<int>> &AdjList,unordered_map<int,bool> &visited,vector<int> &ans,int node){
    queue<int> q;
    q.push(node);
    visited[node] = 1;

    while(!q.empty()){
        int frontNode = q.front();
        q.pop();
        ans.push_back(frontNode);
        for(auto i : AdjList[frontNode]){
            if(!visited[i]){
                q.push(i);
                visited[i] = 1;
            }
        }
    }
}

vector<int> BFS(int vertex, vector<pair<int,int>> edges){
    unordered_map<int,/*set*/list<int>> AdjList;
    vector<int> ans;
    unordered_map<int,bool> visited;

    PrepareAdjList(AdjList, edges);
    
    for(int i = 0; i < vertex; i++){
        if(!visited[i]){
            bfs(AdjList, visited, ans,i);
        }
    }
    return ans;
}

void dfs(int node, unordered_map<int,bool> &visited, unordered_map<int, list<int>>&adj, vector<int> &component){
    component.push_back(node);
    visited[node] = true;

    for(auto i : adj[node]){
        if(!visited[i]){
            dfs(i, visited, adj, component);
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
    
    for(int i = 0; i < v; i++){
        if(!visited[i]){
            vector<int> component;
            dfs(i, visited, adj, component);
            ans.push_back(component);
        }
    }
    return ans;
}

int main(){

}