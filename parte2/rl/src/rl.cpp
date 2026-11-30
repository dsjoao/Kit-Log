#include "rl.hpp"
#include "Data.hpp"
#include "Kruskal.hpp"
#include <vector>

rl::rl()
{

}

rl::rl(int heuristic, Data &data)
{
	this->heuristic = heuristic;

	this->data = &data;
	this->data->read();
	this->dim = data.getDimension();
}

dualLag rl::solveMST(std::vector<double> &lambda)
{
    auto tempCost = this->cost;

    for (size_t i = 0; i < this->dim -1; i++)
        for (size_t j = 0; j < this->dim - 1; j++)
            tempCost[i][j] -= -lambda[i] -lambda[j];

    Kruskal k(tempCost);

    return dualLag{k.MST(this->dim),k.getEdges()};
}


double rl::getLB(double **cost_)
{

	this->cost = std::vector<std::vector<double>>(this->dim - 1, std::vector<double>(this->dim - 1));

	// value for inserting zero later
	this->p.minDist = 99999999999999;

	// matrix cost for kruskal
	for (size_t i = 0; i < this->dim - 1; i++)
		for (size_t j = 0; j < this->dim - 1; j++)
		{
		    this->cost[i][j] = cost_[i + 1][j + 1];

			if(j > i)
			{
			    this->degrees[i].push_back(j);
				this->degrees[j].push_back(i);
			}

			if(this->data->getDistance(i + 1,j + 1) < this->p.minDist)
			{
			    this->p.minDist = this->data->getDistance(i + 1,j + 1);
				this->p.points.first = i;
				this->p.points.second = j;
			}

		}


    double fi;
	double epsilon    = 1;
	double minEpsilon = 1e-5;
	int iter          = 0;
	int maxIter       = 30;


    dualLag best;
    best.objVal         = -999999999999999;
    bool degreeIsNotTwo = true;
    auto currentCost    = this->cost;

    std::vector<double> penalizers(this->dim);

    while(epsilon > minEpsilon)
    {
        auto x = solveMST(penalizers);


        if(x.objVal > best.objVal)
        {
            best = x;
            iter = 0;
        }
        else
        {
            iter++;
            if(iter >= maxIter)
            {
                iter = 0;
                epsilon /= 2;
            }
        }

        double update = 0;
        for (size_t i = 0; i < this->dim; i++)
        {
            update += (2 - this->degrees[i].size()) * (2 - this->degrees[i].size());
        }

        fi = epsilon * (this->heuristic - x.objVal) / update;

        for (size_t i = 0; i < this->dim; i++)
            penalizers[i] += fi * (2 - this->degrees[i].size());

    }

    double opt = best.objVal + this->p.points.first + this->p.points.second;


    this->p.minDist = 99999999999999;
    this->p.points.first = 0;
    this->p.points.second = 0;

    return opt;
}
