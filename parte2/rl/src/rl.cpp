#include "rl.hpp"
#include <vector>

rl::rl(int heuristic, Data &data)
{
	this->heuristic = heuristic;

	this->data = &data;
	this->data->read();

	double **temp = data.getMatrixCost();

	this->cost = std::vector<std::vector<double>>(data.getDimension() - 1, std::vector<double>(data.getDimension() - 1));


	for (size_t i = 0; i < data.getDimension() - 1; i++)
		for (size_t j = 0; j < data.getDimension() - 1; j++)
		{
			this->cost[i][j] = temp[i + 1][j + 1];
		}
}

// função de fazer a 1-tree, ele faz uma mstm, porém não é a 1-tree ainda, tem que ver a menor aresta e coisar entre ela
//
// para usar o algoritmo anterior tratar lambda com um vetor onde cada membro pune uma vértice (lambdai + lambdaj) . Ver imagem do kit

std::vector<std::vector<double>> rl::getOpt1tree()
{
	return std::vector<std::vector<double>>();
}
