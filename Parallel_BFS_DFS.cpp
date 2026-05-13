#include<bits/stdc++.h>
#include<omp.h>
using namespace std;

class Graph
{
    int numVertices;
    vector<vector<int>> adj;

    public:
    Graph(int vertices) : numVertices(vertices) , adj(vertices) {}

    void addEdge(int u , int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void sequentialBFS(int startnode)
    {
        auto start = chrono::high_resolution_clock::now();
        cout<<"Sequential BFS : ";
        vector<bool> visited(numVertices , false);
        queue<int> q;

        visited[startnode] = true;
        q.push(startnode);

        while(!q.empty())
        {
            int node = q.front();
            q.pop();
            cout<<node<<" ";

            for(int it : adj[node])
            {
                if(!visited[it])
                {
                    visited[it] = true;
                    q.push(it);
                }
            }
        }
        cout<<endl;
        auto end = chrono::high_resolution_clock::now();
        cout<<"Time : "<<chrono::duration_cast<chrono::microseconds>(end - start).count() <<" us\n";
    }

    void sequentialDFS(int startnode)
    {
        auto start = chrono::high_resolution_clock::now();
        cout<<"Sequential DFS : ";
        vector<bool> visited(numVertices , false);
        stack<int> st;

        visited[startnode] = true;
        st.push(startnode);

        while(!st.empty())
        {
            int node = st.top();
            st.pop();
            cout<<node<<" ";

            for(int it : adj[node])
            {
                if(!visited[it])
                {
                    visited[it] = true;
                    st.push(it);
                }
            }
        }
        cout<<endl;
        auto end = chrono::high_resolution_clock::now();
        cout << "Time: " << chrono::duration_cast<chrono::microseconds>(end - start).count() << " us\n";
    }

    void ParallelBFS(int startnode)
    {
        auto start = chrono::high_resolution_clock::now();
        cout<<"Parallel BFS : ";
        vector<bool> visited(numVertices,false);
        vector<int> currentlvl , nextlvl;

        visited[startnode] = true;
        currentlvl.push_back(startnode);

        while(!currentlvl.empty())
        {
            for(auto it : currentlvl)
            {
                cout<<it<<" ";
            }
            nextlvl.clear();

            #pragma omp parallel for schedule(dynamic)               //------------------
            for(int i=0;i<currentlvl.size();i++)
            {
                int node = currentlvl[i];
                for(int it : adj[node])
                {
                    #pragma omp critical                             //-------------------
                    {
                        if(!visited[it])
                        {
                            visited[it] = true;
                            nextlvl.push_back(it);
                        }
                    }
                }
            }
            currentlvl = nextlvl;
        }
        cout<<endl;
        auto end = chrono::high_resolution_clock::now();
        cout << "Time: " << chrono::duration_cast<chrono::microseconds>(end - start).count() << " us\n";
    }

    void ParallelDFS(int startnode)
    {
        auto start = chrono::high_resolution_clock::now();
        cout<<"Parallel DFS : ";
        vector<bool> visited(numVertices , false);
        stack<int> st;

        visited[startnode] = true;
        st.push(startnode);

        while(!st.empty())
        {
            int node = st.top();
            st.pop();
            cout<<node<<" ";

            #pragma omp parallel for schedule(dynamic)                        //------------------
            for(int i=0;i<adj[node].size();i++)
            {
                int neighbour = adj[node][i];
                #pragma omp critical                                          //------------------
                {
                    if(!visited[neighbour])
                    {
                        visited[neighbour] = true;
                        st.push(neighbour);
                    }
                }
            }
        }
        cout<<endl;
        auto end = chrono::high_resolution_clock::now();
        cout << "Time: " << chrono::duration_cast<chrono::microseconds>(end - start).count() << " us\n";
    }

};

int main()
{
    Graph g(6);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 4);
    g.addEdge(3, 5);
    g.addEdge(4, 5);

    g.sequentialBFS(0);
    g.sequentialDFS(0);
    g.ParallelBFS(0);
    g.ParallelDFS(0);

    return 0;
}

// g++ -fopenmp -O2  Parallel_BFS_DFS.cpp -o myexe
// ./myexe