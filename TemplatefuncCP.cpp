//**AUTHOR - Akshat Kumar**
//Will Grind Till The End 

#include <iostream>
#include <bits/stdc++.h>
using namespace std;
#define int long long

template <typename T>
ostream& operator << (ostream& out, vector <T> &v) {
  for (int i = 0; i < v.size(); i++) {
    cout << v[i] << " ";
  }
  return out;
}

struct Segt{
  int size ; 
  vector<int> a ;

  void init(int n)
  {
    size = 1  ;
    while(size < n)size *= 2 ; 
    a.assign(2*size , INT_MAX) ; 
  }

  void build(int i , int v , int node , int l , int r)
  {
    if(l == r)
    {
      a[node] = v ; 
      return ; 
    }

    int mid = (l + r)/2 ; 
    if(i <= mid)build(i , v , 2*node + 1 , l , mid) ; 
    else build(i , v , 2*node + 2 , mid + 1 , r) ; 
   
    a[node] = min(a[2*node + 1] , a[2*node + 2]) ; 
  }

  void upd(int i , int v)
  {
    build(i , v , 0 , 0 , size - 1) ; 
  }

  int fnd(int cl , int cr , int node , int l , int r)
  {
    if(cr < l || cl > r)return INT_MAX ; 
    else if(cl >= l && cr <= r)return a[node] ; 

    int mini = INT_MAX ; 
    int mid = (cl + cr)/2  ; 

    mini = min(fnd(cl , mid , 2*node + 1 , l , r) , fnd(mid + 1 , cr , 2*node + 2 , l , r)) ; 
    return mini ;
  }

  int mini(int l , int r)
  {
    return fnd(0 , size-1 , 0 , l , r) ; 
  }
};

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

//gives the divisors of number of 1st n numbers in a 2D vector
vector<vector<int>> divisors(int n)
{
  vector<vector<int>> ans(n + 1) ; 

  for(int i = 1 ; i <= n ; i++)
  {
    for(int j = i ; j <= n ; j += i)ans[j].push_back(i) ; 
  }
  return ans ; 
}

vector<int> geti = {1 , 0 , -1 , 0}; // for traversing in grid 
vector<int> getj = {0 , 1 , 0 , -1}; // for traversing in grid 

bool issafe(int i , int j , int n , int m )// checking the cell is in the grid 
{
    if((i < n) && ( i >= 0) && (j < m) && (j >= 0))return true ;
    return false; 
}

//for all complex modular arithematic use this snipet which goes everthing ex inverse etc ;
//just use Mint var_name and do the coding 
const int MOD = 1e9 + 7;// value for mod given
template<const int mod>
struct mint {
    int val;
    constexpr mint(long long x = 0) : val((x % mod + mod) % mod) {}
    explicit operator int() const { return val; }
    mint& operator+=(const mint &b) { val += b.val; val -= mod * (val >= mod); return *this; }
    mint& operator-=(const mint &b) { val -= b.val; val += mod * (val < 0); return *this; }
    mint& operator*=(const mint &b) { val = 1ll * val * b.val % mod; return *this; }
    mint& operator/=(const mint &b) { return *this *= b.inv(); }
    mint inv() const { int x = 1, y = 0, t; for(int a=val, b=mod; b; swap(a, b), swap(x, y)) t = a/b, a -= t * b, x -= t * y; return mint(x); }
    mint power(int b) const { mint a = *this, res(1); for(; b; a *= a, b /= 2)  if(b & 1) res *= a; return res; }
    mint operator-() const { return val == 0 ? 0 : mod - val; }
    mint& operator++() { val = val == mod - 1 ? 0 : val + 1; return *this; }
    mint& operator--() { val = val == 0 ? mod - 1 : val - 1; return *this; }
    mint operator++(int32_t) { mint before = *this; ++*this; return before; }
    mint operator--(int32_t) { mint before = *this; --*this; return before; }
    friend mint operator+(const mint &a, const mint &b) {return mint(a) += b;}
    friend mint operator-(const mint &a, const mint &b) {return mint(a) -= b;}
    friend mint operator*(const mint &a, const mint &b) {return mint(a) *= b;}
    friend mint operator/(const mint &a, const mint &b) {return mint(a) /= b;}
    friend bool operator==(const mint &a, const mint &b) {return a.val == b.val;}
    friend bool operator!=(const mint &a, const mint &b) {return a.val != b.val;}
    friend bool operator<(const mint &a, const mint &b) {return a.val < b.val;}
    friend istream& operator>>(istream &in, mint &a) {return in >> a.val;}
    friend ostream& operator<<(ostream &os, const mint &a) {return os << a.val;}
};
using Mint = mint<MOD>;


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

