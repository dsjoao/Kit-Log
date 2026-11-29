#pragma once
#include "Kruskal.hpp"
#include "Data.hpp"
#include <vector>


class rl
{
	public:

		std::vector<int> penalizers;
		Data *data;
		double fi;
		double epsilon = 1;
		double maxEpsilon = 1e-5;
		int iter = 0;
		int maxIter = 30;
		int heuristic;
		std::vector<std::vector<double>> cost;

		rl(int heuristic, Data &data);

	std::vector<std::vector<double>> getOpt1tree();

};
