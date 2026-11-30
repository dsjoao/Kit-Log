#pragma once
#include "Kruskal.hpp"
#include "Data.hpp"
#include <map>
#include <utility>
#include <vector>


struct closestPoints
{
    double minDist;
    std::pair<int, int> points;
};

struct dualLag
{
    double objVal;
    vii tree;
};


class rl
{

		Data *data;
		int dim;
		int heuristic;
		std::vector<std::vector<double>> cost;
		closestPoints p;

		dualLag solveMST(std::vector<double> &lambda);

public:


        std::map<int, std::vector<int>> degrees;

		rl(int heuristic, Data &data);
		rl();

		double getLB(double **cost_);

};
