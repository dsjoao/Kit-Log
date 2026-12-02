#include "BnBRL.hpp"
#include "Data.hpp"
#include "Kruskal.hpp"
#include <string>


int main(int argc,char *argv[])
{
    Data data = Data(argc, argv[1]);

    int modeBnB = std::stoi(argv[2]);

	BnBRL solver(data, modeBnB, std::stoi(argv[3]));

	Kruskal k(solver.cost);

	std::cout << k.MST(solver.dim) << '\n';

	auto x = k.getEdges();

	for (auto &var : solver.cost)
	{
	    std::cout << '\n';
	    for (auto &rav : var)
		{
					std::cout << rav  << " ";
		}
	}

	std::cout << '\n';

 	for (size_t i = 0; i < x.size(); i++)
	{
		std::cout << x[i].first + 2 << "->" << x[i].second + 2 << '\n';
	}

    std::cout << '\n' << solver.solve();

	return 0;
}
