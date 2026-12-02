#pragma once

#include "Data.hpp"
#include <map>
#include <queue>
#include <stack>
#include <utility>
#include <vector>
#include <cassert>

struct Node
	{
		std::vector<std::pair<int, int>> excluded_arcs;
		std::vector<double> lambda;
		std::vector<int> degrees;
		std::map<int, std::vector<int>> connections;


		double LB;
		int choosen;
		bool feasible;

		bool operator<(const Node &node) const;

		Node(std::vector<double> lambda)
		{
		    this->lambda = lambda;
		}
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

	int solve();
	int solve(std::priority_queue<Node> &tree);
	int solve(std::stack<Node> &tree);
	int solve(std::queue<Node> &tree);

	std::vector<std::vector<int>> getAdjList(Node *node);
	int getChoosen(Node *node);
	bool isFeasible(Node *node);

	double rl(Node *node, std::vector<std::vector<double>> &cost);

	void makeOneTree(std::vector<pair<int, int>> mst, Node *node, double &objVal);
};
