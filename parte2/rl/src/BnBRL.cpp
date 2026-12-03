#include "BnBRL.hpp"
#include <cassert>
#include <cstring>
#include <queue>
#include <stack>
#include <vector>

BnBRL::BnBRL(Data& data_, int modeBnB, int heuristic) {
  this->data = &data_;
  this->heuristic = heuristic;

  assert((this->data != NULL) && "erro iniciando data");

  this->data->read();

  this->dim = data->getDimension();

  this->cost = std::vector<std::vector<double>>(this->dim - 1, std::vector<double>(this->dim - 1));

  this->Bstrat = modeBnB;

}

void BnBRL::updateNode(Node *node) {

	if (node->lambda.empty())
      node->lambda = std::vector<double>(this->dim, 0);

  node->LB = rl(node, cost);

  node->choosen  = getChoosen(node);
  node->feasible = isFeasible(node);

}

double BnBRL::solve()
{
  if (this->Bstrat == 0)
  {
      std::priority_queue<Node> tree;
      return this->solve(tree);
  }
  else if(this->Bstrat == 1)
  {
      std::stack<Node> tree;
      return this->solve(tree);
  }
  else if(this->Bstrat == 2)
  {
      std::queue<Node> tree;
      return this->solve(tree);
  }

  return 0;

}


double BnBRL::solve(std::queue<Node> &tree) {
  Node root;
  updateNode(&root);

  tree.push(root);
  double UP = this->heuristic + 1;

  while (!tree.empty()) {
    auto node = tree.front();
    tree.pop();

    if(node.LB > UP) continue;

    if (node.feasible)
    {
      if (node.LB < UP)
        UP = node.LB;
      continue;
    }

    auto adj = getAdjList(&node);
      for (size_t i = 0; i < adj[node.choosen].size(); i++) {
          Node n = node;
          n.excluded_arcs = node.excluded_arcs;



        std::pair<int, int> excluded_arcs = {
            node.choosen,
            adj[node.choosen][i]};

        n.excluded_arcs.push_back(excluded_arcs);
        updateNode(&n);

        if (n.LB <= UP)
        {
          tree.push(n);
        }
      }
    }

    return UP;
  }

double BnBRL::solve(std::stack<Node> &tree)
{

  Node root;

  updateNode(&root);

  tree.push(root);
  double UP = this->heuristic + 1;

  while (!tree.empty()) {
    auto node = tree.top();
    tree.pop();


    if(node.LB > UP) continue;


    if (node.feasible)
    {

      if (node.LB < UP)
      {
          UP = node.LB;
      }
      continue;
    }

    	auto adj = getAdjList(&node);
      for (size_t i = 0; i < adj[node.choosen].size(); i++) {
          Node n = node;
          n.excluded_arcs = node.excluded_arcs;



        std::pair<int, int> excluded_arcs = {
            node.choosen,
            adj[node.choosen][i]};

        n.excluded_arcs.push_back(excluded_arcs);
        updateNode(&n);

        if (n.LB <= UP)
        {
          tree.push(n);
        }
      }
    }

    return UP;
  }


double BnBRL::solve(std::priority_queue<Node> &tree) {


  Node root;
  updateNode(&root);

  tree.push(root);
  double UP = this->heuristic + 1;

  while (!tree.empty()) {
    auto node = tree.top();
    tree.pop();

    if(node.LB > UP) continue;

    if (node.feasible) {
      if (node.LB < UP)
        UP = node.LB;
      continue;
    }

    	auto adj = getAdjList(&node);
      for (size_t i = 0; i < adj[node.choosen].size(); i++) {
          Node n = node;
          n.excluded_arcs = node.excluded_arcs;



        std::pair<int, int> excluded_arcs = {
            node.choosen,
            adj[node.choosen][i]};

        n.excluded_arcs.push_back(excluded_arcs);
        updateNode(&n);

        if (n.LB <= UP)
        {
          tree.push(n);
        }
      }
    }

    return UP;
  }
