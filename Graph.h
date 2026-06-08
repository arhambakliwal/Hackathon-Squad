#pragma once
#include <vector>
#include <algorithm>
#include <queue>
#include <utility>
#include <unordered_set>

class Graph
{
      private:
            // struct for Connected Component
            struct CC
            {
                  bool cyclic;
                  std::vector<int> vertices;
                  // vertices are stored in order of visit in BFS
            };
            std::vector<long long> vertices;
            std::vector<std::vector<int>> adjList;

            std::vector<bool> visited;
            // maximum sum of weights of subtree rooted at v depending on inclusion of the vertex v
            // {vertex include, vertex excluded}
            std::vector<std::pair<long long, long long>> weight_sum;
            
            std::vector<CC> CCs();
            CC BFS(std::vector<char>& color, std::vector<int>& parent, int vertex);
            void computeWeightSum(const CC& cc);
            void maximumTree(int vert, std::vector<int>& verts);
            long long localSearch(std::vector<int>& verts, std::vector<int>& chosen_nbr);
            void maximumCyclic(const std::vector<int>& vts, std::vector<int>& verts, std::vector<bool>& blocked);
            void maximumCC(const CC& cc, std::vector<int>& verts, std::vector<bool>& blocked, std::vector<int>& chosen_nbr);
      
      public:
            Graph(std::vector<long long> verts);
            void addEdge(int src, int dest);
            std::vector<int> maxIndependentSet();
};