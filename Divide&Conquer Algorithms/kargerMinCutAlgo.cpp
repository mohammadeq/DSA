// Programming Assignment #4 Course "Algorithm specialization by stranford"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;


int findParent(int x, vector<int>& parent){
    if(parent[x] == x) 
        return x;
    return parent[x] = findParent(parent[x], parent);
}

int runKarger(int n, vector<pair<int,int>>& edges, mt19937& gen ){

    vector<int> parent(n+1);
    for(int i = 1; i <= n; i++){
        parent[i] = i;
    }

    shuffle(edges.begin(), edges.end(), gen);
    
    int groups = n;
    for(auto& edge: edges){
        if(groups == 2)
            break;
        int g1 = findParent(edge.first, parent);
        int g2 = findParent(edge.second, parent);

        if(g1 != g2){
            parent[g1] = g2;
            groups--;
        }

    }

    int cut=0;
    for(auto& edge: edges){
        if(findParent(edge.first, parent) != findParent(edge.second, parent)){
            cut++;
        }
    }

    return cut;
}


int main() {
    ifstream file("kargerMinCut.txt");
    if (!file) {
        cout << "Couldn't open the file\n";
        return 1;
    }

    vector<pair<int, int>> edges;
    int n = 0;
    string line;

    while (getline(file, line)) {
        stringstream lineNnums(line);
        int u, v;
        if (!(lineNnums >> u)) 
            continue; 
        n = max(n, u);

        while (lineNnums >> v) {
            if (u < v) { 
                edges.push_back({u, v});
            }
        }
    }

    mt19937 gen(random_device{}());

    int minCut = edges.size();
    int trials = 200;

    for (int i = 0; i < trials; i++) {
        int cut = runKarger(n, edges, gen);
        minCut = min(minCut, cut);
    }

    cout << "Minimum Cut: " << minCut << "\n";
    return 0;
}