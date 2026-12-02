#include "BnBRL.hpp"
#include "Kruskal.hpp"
#include <algorithm>
#include <map>
#include <utility>
#include <vector>

void BnBRL::makeOneTree(std::vector<pair<int, int>> mst, Node *node, double &objVal)
{
    std::pair<std::pair<int, int>, double> lowestDistAndIdxs = {{0,0},9999999};


    for (size_t i = 0; i < mst.size() - 1; i++)
    {
       node->connections[mst[i].first].push_back(mst[i].second);
       node->connections[mst[i].second].push_back(mst[i].second);

       if (mst[i].first < lowestDistAndIdxs.second)
       {
           lowestDistAndIdxs.second = this->data->getDistance(mst[i].first, mst[i].second);
           lowestDistAndIdxs.first.first = mst[i].first;
           lowestDistAndIdxs.first.second = mst[i].second;
       }

    }

    for (size_t i = 0; i < this->dim; i++)
    {
        node->degrees.push_back(node->connections[i].size());
    }

    objVal += data->getDistance(lowestDistAndIdxs.first.first, 1) + data->getDistance(lowestDistAndIdxs.first.second, 1);
}



double BnBRL::rl(Node *node, std::vector<std::vector<double>> &cost)
{
    std::vector<double> currLambda = node->lambda;
    double epsilon = 1, minEpsilon = 1e-5;
    int it = 0;
    int maxIt = 30;
    double fi;

    // talvez de pra tirar esse loop e botar em update node
    for (size_t i = 0; i < this->dim - 1; i++)
        for (size_t j = 0; j < this->dim - 1; j++)
            this->cost[i][j] -=  +currLambda[i] +currLambda[j];


    double bestX = -9999999999;
    Kruskal kruskal(cost);
    while (epsilon > minEpsilon && std::any_of(node->degrees.begin(), node->degrees.end(), [](int x) { return x != 2; }))
    {
        auto x = kruskal.MST(this->dim);
        auto s = kruskal.getEdges();

        makeOneTree(s,node,x);

        if (x > bestX)
        {
            bestX = x;
            node->lambda = currLambda;
            it = 0;
        }
        else
        {
            it++;
            if(it >= maxIt)
            {
                it = 0;
                epsilon /= 2;
            }
        }
        int ssum = 0;
        for (auto var : node->degrees)
            ssum += (2 - var) * (2 - var);

        fi = epsilon * (this->heuristic - x) * ssum;

        for (int i = 0; i < this->dim - 1; i++)
            currLambda[i] += fi * (2 - node->degrees[i]);

    }
    return bestX;
}
