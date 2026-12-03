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

    std::cout << '\n' << solver.solve();

	return 0;
}
