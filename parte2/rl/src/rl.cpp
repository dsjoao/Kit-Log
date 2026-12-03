#include "BnBRL.hpp"
#include "Kruskal.hpp"
#include <utility>
#include <vector>

std::vector<std::vector<int>> BnBRL::makeOneTree(std::vector<pair<int, int>> mst, Node *node, double &objVal, std::vector<double> &lambda)
{
	std::vector<std::vector<int>> temp(this->dim, std::vector<int>(this->dim,0));

	for (auto &var : mst)
	{
			temp[var.first + 1][var.second + 1] = 1;
	}

	double lowDist = 99999999, lowDist2 = 99999999;
	std::pair<int, int> lowPair = {-1, -1};
	for (int j = 1; j < this->dim; j++)
	{
			bool excluded = false;
			for (auto &var : node->excluded_arcs)
				if ((var.first == 0 && var.second == j) || (var.first == j && var.second == 0))
					excluded = true;
			if (excluded) continue;

			double c = this->data->getDistance(1, j + 1) - lambda[0] - lambda[j];
			if (c < lowDist)
			{
				lowDist2 = lowDist;
				lowPair.second = lowPair.first;
				lowDist = c;
				lowPair.first = j;
			}
			else if (c < lowDist2)
			{
				lowDist2 = c;
				lowPair.second = j;
			}
	}

	if (lowPair.second == -1)
	{
		objVal = 99999999;
		return temp;
	}

	temp[lowPair.first][0] = 1;
	temp[0][lowPair.second] = 1;

	objVal += lowDist + lowDist2;

	return temp;
}

int getDegree(int idx, Node *node)
{
	int count = 0;

	for (size_t i = 0; i < node->oneTree.size(); i++)
	{
		count += node->oneTree[idx][i];
		count += node->oneTree[i][idx];
	}

	return count;
}


double BnBRL::rl(Node *node, std::vector<std::vector<double>> &cost)
{
	std::vector<double> currLambda = node->lambda;
	double epsilon = 1, minEpsilon = 1e-5;
	int it = 0, maxIt = 30;

	double fi;

	double bestX = -99999999;
	std::vector<std::vector<int>> bestOneTree;


	while (epsilon > minEpsilon) //condição 2 ber dps
	{
  		for (int i = 0; i < this->dim - 1; i++)
      		for (int j = 0; j < this->dim - 1; j++)
        		this->cost[i][j] = data->getDistance(i + 2, j + 2) -currLambda[i + 1] -currLambda[j + 1];

		for (auto &var : node->excluded_arcs)
			if (var.first > 0 && var.second > 0)
			{
				this->cost[var.first - 1][var.second - 1] = 99999999;
				this->cost[var.second - 1][var.first - 1] = 99999999;
			}

		Kruskal k(cost);
		double x = k.MST(this->dim);
		auto s = k.getEdges();
		auto oneTree = makeOneTree(s, node, x, currLambda);

		for (int i = 0; i < this->dim; i++)
			x += 2 * currLambda[i];

		if(x > bestX)
		{
			bestX = x;
			node->lambda = currLambda;
			bestOneTree = oneTree;
			it = 0;
		}
		else
		{
			it++;
			if(it >= maxIt)
			{
				it = 0;
				epsilon = epsilon / 2;
			}
		}
		node->oneTree = oneTree;

		int l = 0;
		for (size_t i = 0; i < this->dim; i++)
		{
			int temp = getDegree(i,node);
			l += (2 - temp) * (2 - temp);
		}

		fi = epsilon * ((this->heuristic - x) / l );

		for (int i = 0; i < this->dim; i++)
		{
			currLambda[i] += fi * (2 - getDegree(i, node));
		}

	}
	node->oneTree = bestOneTree;
	return bestX;
}


int BnBRL::getChoosen(Node *node)
{
	int high = 0, choosen = 0;

	for (size_t i = 0; i < this->dim; i++)
	{
		int temp = getDegree(i, node);
		if (temp > high)
		{
			high = temp;
			choosen = i;
		}
	}

    return choosen;
}

bool BnBRL::isFeasible(Node *node)
{
	for (size_t i = 0; i < this->dim; i++)
		if (getDegree(i, node) != 2) return false;

	return true;
}

std::vector<std::vector<int>> BnBRL::getAdjList(Node *node)
{
	std::vector<std::vector<int>> adj(this->dim);
	for (size_t i = 0; i < node->oneTree.size(); i++)
		for (size_t j = 0; j < node->oneTree.size(); j++)
			if (node->oneTree[i][j] == 1)
			{
				adj[i].push_back(j);
				adj[j].push_back(i);
			}

	return adj;
}


bool Node::operator<(const Node &node) const
{
    return this->LB > node.LB;
}
