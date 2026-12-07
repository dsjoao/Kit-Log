#include "separation.h"
#include <algorithm>
#include <vector>

// parte inicial do algoritmo, inicia variáveis, nesse caso S0 começa com o vértice 1
void maxBackInnit(std::vector<double> &maxBackVal, double &cutVal, double &minCutVal, int n, double **x, std::vector<int> &S, std::vector<int> &V)
{
	for (size_t j = 1; j < n; j++)
	{
		maxBackVal[j] = x[0][j];
	}

	cutVal = 0;
	for (size_t i = 1; i < n; i++)
	{
		cutVal += x[0][i];
	}

	minCutVal = cutVal;

	S = {1};

	// inicia V com todos os vértices menos 1
	for (size_t i = 2; i < n + 1; i++)
	{
		V.push_back(i);
	}


}


int delta(int i, int n, double **x)
{
	int degree = 0;
	for (size_t j = 1; j < n; j++)
	{
		if(j > i) continue;

		if(x[i][j] == 1) degree++;
	}

	return degree;

}


std::vector<std::vector<int>> MaxBack(double **x, int n)
{
	std::vector<double> maxBackVal(n);
	double cutVal;
	double minCutVal;
	std::vector<int> S;
	std::vector<int> V;

	maxBackInnit(maxBackVal, cutVal, minCutVal, n, x, S, V);


	std::vector<int> currS = S;
	for (size_t k = 1; k < n - 1; k++) // |S0| nesse caso é 1, ent k < n - 1
	{
		auto i = *std::max_element(maxBackVal.begin(), maxBackVal.end()); // talvez alterar isso aq
		currS.push_back(i);


	}




}
