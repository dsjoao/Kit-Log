#pragma once

#include "Data.hpp"
#include <queue>
#include <stack>
#include <utility>
#include <vector>
#include <cassert>

struct Node
	{
		std::vector<std::pair<int, int>> excluded_arcs;
		std::vector<double> lambda;
		std::vector<std::vector<int>> oneTree;

		double LB;
		int choosen;
		bool feasible;

		bool operator<(const Node &node) const;
	};



class BnBRL
{

    public:

	std::vector<std::vector<double>> cost;
	int dim;
	int Bstrat = 0;
	Data *data = NULL;
	int heuristic;


	BnBRL(Data& data_, int modeBnB, int heuristic);

	void updateNode(Node *node);

	double solve();
	double solve(std::priority_queue<Node> &tree);
	double solve(std::stack<Node> &tree);
	double solve(std::queue<Node> &tree);

	std::vector<std::vector<int>> getAdjList(Node *node);
	int getChoosen(Node *node);
	bool isFeasible(Node *node);

	double rl(Node *node, std::vector<std::vector<double>> &cost);

	std::vector<std::vector<int>> makeOneTree(std::vector<pair<int, int>> mst, Node *node, double &objVal, std::vector<double> &lambda);


};
