#include <iostream>
#include "Graph.h"

int main()
{
      size_t i;
      int n, m, u, v;
      long long sum;
      std::cin>>n;
      std::cin>>m;
      std::vector<long long> s(n);
      std::vector<int> verts;
      for(i=0; i<s.size(); i++)
      {
            std::cin>>s[i];
      }
      Graph g(s);
      for(i=0; i<(size_t)m; i++)
      {
            std::cin>>u;
            std::cin>>v;
            g.addEdge(u-1, v-1);
      }
      verts=g.maxIndependentSet();
      std::sort(verts.begin(), verts.end());
      for(i=0, sum=0; i<verts.size(); i++)
      {
            sum+=(long long)s[verts[i]];
      }
      std::cout<<sum<<std::endl;
      std::cout<<verts[0]+1;
      for(i=1; i<verts.size(); i++)
      {
            std::cout<<" "<<verts[i]+1;
      }
      std::cout<<std::endl;
      return 0;
}