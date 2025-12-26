//**AUTHOR - Akshat Kumar**
//Will Grind Till The End 

#include <iostream>
#include <bits/stdc++.h>
using namespace std;
#define int long long

int inverse(int a , int mod) 
{
  //gives the modular inverse of a wrt. mod when mod is prime or gcd(a , mod) = 1
  return (a <= 1 ? a : mod - (long long)(mod/a) * inverse(mod % a , mod) % mod ) ;
}

class DisjointSet
{
  /*
    Used in dynamic graphs , 
    if two nodes have diff Upar then they are not in same con comp ,
    union dynamically updates the Upar if a node from U - V 
    unionbySize :- connect the component having lower size with higher size
  */
  vector<int> size , parent ;

  public: 
  DisjointSet(int n)
  {
    size.resize(n+1 , 1LL) ;
    parent.resize(n+1) ;
    for(int i = 0 ; i <= n ; i++)parent[i] = i ;
  }
  
  int findUpar(int node)// finds the ultimate parent of the node ;
  {
    if(parent[node] == node)return node ;
    else return parent[node] = findUpar(parent[node]) ;//recursion to find the ultimate par , with path compression ; 
  }
  
  void unionbySize(int u , int v)// dynamically adds con comp containing u and v
  {
    int ult_u = findUpar(u) , ult_v = findUpar(v) ;

    if(ult_u == ult_v)return ;
    else if(size[ult_u] > size[ult_v])
    {
      size[ult_u] += size[ult_v] ;
      parent[ult_v] = ult_u ;
    }
    else 
    {
      size[ult_v] += size[ult_u] ;
      parent[ult_u] = ult_v ;
    }
  }

  bool find_in_same_set(int u, int v)//is u and v connected in same component of graph
  {
    if(findUpar(u) == findUpar(v))return true ;
    return false ;
  }
};

//Seive func for getting the prime numbers till n in hash
vector<int> seivehash(int n) // returns the hash vector
{
    // Tc - O(n) + O(nlog(log(n)))
    vector<int> hash(n+1,1) ;
    hash[0] = 0 ; hash[1] = 0 ;

    for(int i = 2 ; i*i <= n ; i++)
    {
        for(int j = i*i ; j <= n ; j += i )
        {
            if(hash[j] == 1)hash[j] = 0 ;
        }
    }
    return hash ;
}

//Seive func for getting the prime factors of all numbers for 2 -> n in a 2d vector
vector<vector<int>> seivefac(int n) // returns the 2D vector
{
    // Tc - O(n) + O(nlog(log(n)))
    vector<vector<int>> fac(n+1) ;

    for(int i = 2 ; i <= n ; i++)
    {
      if(!fac[i].empty())continue ;
      
      for(int j = i ; j <= n ; j += i )
      {
        fac[j].push_back(i) ;
      }
    }
    return fac ;
}

vector<int> geti = {1 , 0 , -1 , 0}; // for traversing in grid 
vector<int> getj = {0 , 1 , 0 , -1}; // for traversing in grid 

bool issafe(int i , int j , int n , int m )// checking the cell is in the grid 
{
    if((i < n) && ( i >= 0) && (j < m) && (j >= 0))return true ;
    return false; 
}


int32_t main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  #ifndef ONLINE_JUDGE
  freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);
  #endif

  int t;
  cin >> t;

  while (t--)
  { 
    
  }
  return 0;
}

