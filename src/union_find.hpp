// Baseado em: "#05 Introdução ao c++ / Union Find ou Disjoint Set Union",
// Tamarutaca Unifei (YouTube) - https://www.youtube.com/watch?v=cuezLZvnoms
#include <iostream>
#include <vector>
using namespace std;


class union_find {
    private:
    vector<int> p;
    vector<int> rank;
    int n;
    union_find(int _n){
        n = _n;
        p.assign(n, 0);
        rank.assign(n, 0);
        for(int i = 0; i < n; ++i){
            p[i] = i;
        }
    }
    int find_set(int i){ return p[i] == i ? i : p[i] = find_set(p[i]); }
    bool is_same_set(int i, int j){
        return find_set(i) == find_set(j);
    }
    void union_set(int i, int j){
        if (!is_same_set(i,j)){
            int x = find_set(i);
            int y = find_set(j);
            if (rank[x] > rank[y]){
                p[y] = x;
            }else{
                p[x] = y;
                if (rank[x] == rank[y]){
                    ++rank[y];
                }
            }
        }
    }
};
