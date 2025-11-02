// This file contains all the template funcs of number theory
//**AUTHOR - Akshat Kumar**
//Will Grind Till The End 

#include <iostream>
#include <bits/stdc++.h>
using namespace std;
#define int long long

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

