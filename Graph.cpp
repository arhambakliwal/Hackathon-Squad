#include "Graph.h"
Graph::Graph(std::vector<long long> verts):vertices(verts)
{
      adjList.resize(verts.size());
      visited.assign(verts.size(), false);
      weight_sum.assign(verts.size(), {-1, -1});
}

void Graph::addEdge(int src, int dest)
{
      if(src>=0 && src<(int)adjList.size() && dest>=0 && dest<(int)adjList.size() && src!=dest)
      {
            adjList[src].push_back(dest);
            adjList[dest].push_back(src);
      }
}

// Identify all the connected components using Breadth First Search
std::vector<Graph::CC> Graph::CCs()
{
      size_t i;
      std::vector<CC> cc;
      std::vector<char> color(vertices.size(), 'W');
      std::vector<int> parent(vertices.size(), -1);
      for(i=0; i<vertices.size(); i++)
      {
            if(color[i]=='W')
            {
                  cc.push_back(std::move(BFS(color, parent, i)));
            }
      }
      return cc;
}

Graph::CC Graph::BFS(std::vector<char>& color, std::vector<int>& parent, int vert)
{
      CC cc;
      int v;
      std::queue<int> q;
      q.push(vert);
      cc.cyclic=false;
      color[vert]='G';
      while(!q.empty())
      {
            v=q.front();
            q.pop();
            cc.vertices.push_back(v);
            for(int n:adjList[v])
            {
                  if(color[n]=='W')
                  {
                        parent[n]=v;
                        color[n]='G';
                        q.push(n);
                  }
                  else if(n!=parent[v])
                  {
                       cc.cyclic=true;
                  }
            }
            color[v]='B';
      }
      return cc;
}

// Compute the maximum sum of weights of the subtree rooted at the vertex depending on whether the root is included
// {the vertex is included, the vertex is not included}
// Preferred iterative solution to avoid stack overflow  
void Graph::computeWeightSum(const CC& cc)
{
      int i;
      // Since cc.vertices are in BFS order, the parent always comes before its children
      for(i=cc.vertices.size()-1; i>=0; i--)
      {
            weight_sum[cc.vertices[i]].first=vertices[cc.vertices[i]];
            weight_sum[cc.vertices[i]].second=0;
            for(auto v:adjList[cc.vertices[i]])
            {
                  if(weight_sum[v].first!=-1)// if it is not parent i.e. not processed before as a child
                  {
                        weight_sum[cc.vertices[i]].first+=weight_sum[v].second;
                        weight_sum[cc.vertices[i]].second+=std::max(weight_sum[v].first, weight_sum[v].second);
                  }
            }
      }
}

// Find the maximum weighted independent set for a tree using precomputed weight_sum values
void Graph::maximumTree(int vert, std::vector<int>& verts)
{
      std::queue<std::pair<int, bool>> q;
      if(weight_sum[vert].first>weight_sum[vert].second)
      {
            q.push({vert, true});
      }
      else
      {
            q.push({vert, false});
      }
      while(!q.empty())
      {
            auto [v, inc]=q.front();
            visited[v]=true;
            q.pop();
            if(inc)
            {
                  verts.push_back(v);
            }
            for(int n:adjList[v])
            {
                  if(!visited[n])
                  {
                        if(!inc && weight_sum[n].first>weight_sum[n].second)
                        {
                              q.push({n, true});
                        }
                        else
                        {
                              q.push({n, false});
                        }
                  }
            }
      }
}

// Find a maximal weighted independent set using a greedy approach based on the heuristic weight(v)/(deg(v)+1)  
void Graph::maximumCyclic(const std::vector<int>& vts, std::vector<int>& verts, std::vector<bool>& blocked)
{
      size_t i;
      std::vector<std::pair<double, int>> weight_vert(vts.size());
      for(i=0; i<vts.size(); i++)
      {
            weight_vert[i].first=vertices[vts[i]]/(adjList[vts[i]].size()+1.0);
            weight_vert[i].second=vts[i];
      }
      // sorting in order of decreasing priority
      std::sort(weight_vert.begin(), weight_vert.end(), std::greater<>());
      for(auto [wt, v]:weight_vert)
      {
            if(!blocked[v])
            {
                  verts.push_back(v);
                  blocked[v]=true;
                  for(int n:adjList[v])
                  {
                        blocked[n]=true;
                  }
            }
      }
      for(int n:vts)
      {
            blocked[n]=false;
      }
      // we only disturb blocked for the connected component currently being processed
      // every time at start blocked is all false
}

// Finds the maximum weighted independent set of vertices for a connected component
void Graph::maximumCC(const CC& cc, std::vector<int>& verts, std::vector<bool>& blocked, std::vector<int>& chosen_nbr)
{
      size_t i;
      long long edge_count;
      std::vector<int> temp;
      if(!cc.cyclic)
      {
            // If the connected component is acyclic, we can use DP on the tree to get the exact answer
            computeWeightSum(cc);
            maximumTree(cc.vertices[0], verts);
      }
      else
      {
            // For a cyclic component, we use heuristic-based method
            maximumCyclic(cc.vertices, temp, blocked);
            edge_count=0;
            for(auto v:cc.vertices)
            {
                  edge_count+=(long long)adjList[v].size();
            }
            edge_count/=2;
            // Ensuring that time limit does not exceed
            if(edge_count<=1000000)
            {
                  // Local Search
                  for(i=0; i<temp.size(); i++)
                  {
                        for(int n:adjList[temp[i]])
                        {
                              chosen_nbr[n]++;
                        }
                  }
                  while(localSearch(temp, chosen_nbr)>0)
                  {
                  }
                  for(int n:cc.vertices)
                  {
                        chosen_nbr[n]=0;
                  }
            }
            verts.insert(verts.end(), temp.begin(), temp.end());
      }
}

// If profitable, replace a vertex of the result with its compatible neighbours
long long Graph::localSearch(std::vector<int>& verts, std::vector<int>& chosen_nbr)
{
      long long gain;
      size_t i, j;
      std::unordered_set<int> local_blocked;
      std::vector<int> temp;
      for(i=0, gain=0; i<verts.size(); i++)
      {
            gain=-vertices[verts[i]];// suppose we remove this vertex
            for(int n:adjList[verts[i]])
            {
                  // the only chosen neighbour in current set is the vertex we will remove
                  if(chosen_nbr[n]==1 && !local_blocked.count(n))// if there is no neighbour of the vertex in the new set formed
                  {
                        temp.push_back(n);
                        for(int v:adjList[n])
                        {
                              local_blocked.insert(v);
                        }
                        gain+=vertices[n];
                  }
            }
            if(gain>0)// If the gain is positive
            {
                  // replace the vertex by its compatible neighbours
                  for(int n:adjList[verts[i]])
                  {
                        chosen_nbr[n]--;
                  }
                  for(j=0; j<temp.size(); j++)
                  {
                        for(int n:adjList[temp[j]])
                        {
                              chosen_nbr[n]++;
                        }
                  }
                  verts[i]=temp[0];
                  for(j=1; j<temp.size(); j++)
                  {
                        verts.push_back(temp[j]);
                  }
                  break;
            }
            local_blocked.clear();
            temp.clear();
      }
      return gain;
}

// Finding maximum weighted independent set of the graph by splitting into connected components
std::vector<int> Graph::maxIndependentSet()
{
      size_t i;
      std::vector<CC> ccs;
      std::vector<int> verts;
      std::vector<bool> blocked(vertices.size(), false);
      std::vector<int> chosen_nbr(vertices.size(), 0);
      for(i=0; i<adjList.size(); i++)
      {
            sort(adjList[i].begin(), adjList[i].end(), std::greater<int>());
      }
      ccs=CCs();
      for(i=0; i<ccs.size(); i++)
      {
            maximumCC(ccs[i], verts, blocked, chosen_nbr);
      }
      return verts;
}