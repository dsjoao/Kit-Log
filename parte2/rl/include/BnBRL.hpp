#pragma once

#include "Data.hpp"
#include "Kruskal.hpp"
#include <queue>
#include <stack>
#include <utility>
#include <vector>
#include <cassert>

struct Node
	{
		std::vector<std::pair<int, int>> excluded_arcs;
		std::vector<std::vector<int>> subtours;

		double LB;
		int choosen;
		bool feasible;

		bool operator<(const Node &node) const;
	};



class BnBRL
{


    public:

	double **cost;
	int dim;
	int Bstrat = 0;
	Data *data = NULL;
	int UBRelax;

	BnBRL(Data& data_, int modeBnB, int UBRelax);

	void updateNode(Node *node);

	int solve();
	int solve(std::priority_queue<Node> &tree);
	int solve(std::stack<Node> &tree);
	int solve(std::queue<Node> &tree);

	int getChoosen(Node *node);
	bool isFeasible(Node *node);

	Node* BranchOut();

};
