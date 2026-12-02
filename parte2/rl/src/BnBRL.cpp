#include "BnBRL.hpp"
#include <cassert>
#include <cstring>
#include <iostream>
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


  for (int i = 0; i < this->dim - 1; i++)
    for (int j = 0; j < this->dim - 1; j++)
      this->cost[i][j] = data->getDistance(i + 2, j + 2);

  this->Bstrat = modeBnB;

}


void BnBRL::updateNode(Node *node) {

    for (int i = 0; i < this->dim - 1; i++)
      for (int j = 0; j < this->dim - 1; j++)
        this->cost[i][j] = data->getDistance(i + 2, j + 2);

  for (auto &var : node->excluded_arcs)
      this->cost[var.first - 1][var.second - 1] = 99999999;


  node->LB = rl(node, cost);

  node->choosen  = getChoosen(node);
  node->feasible = isFeasible(node);


}

int BnBRL::solve()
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

int BnBRL::solve(std::queue<Node> &tree) {
  std::vector<double> initLamb(this->dim - 1 ,0);
  Node root(initLamb);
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

    for (size_t i = 0; i < node.connections[node.choosen].size() - 1; i++) {
        Node n = node;
        n.excluded_arcs = node.excluded_arcs;



      std::pair<int, int> excluded_arcs = {
          node.choosen,
          node.connections[node.choosen][i]};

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

int BnBRL::solve(std::stack<Node> &tree)
{
  std::vector<double> initLamb(this->dim,0);
  Node root(initLamb);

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


    for (size_t i = 0; i < node.connections[node.choosen].size() - 1; i++) {
        Node n = node;
        n.excluded_arcs = node.excluded_arcs;

      std::pair<int, int> excluded_arcs = {
          node.choosen,
          node.connections[node.choosen][i]};

      n.excluded_arcs.push_back(excluded_arcs);
      updateNode(&n);

      if (n.LB <= UP)
        tree.push(n);
    }
  }
  return UP;
}


int BnBRL::solve(std::priority_queue<Node> &tree) {

  std::vector<double> initLamb(this->dim,0);
  Node root(initLamb);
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

    for (size_t i = 0; i < node.connections[node.choosen].size() - 1; i++) {
        Node n = node;
        n.excluded_arcs = node.excluded_arcs;

      std::pair<int, int> excluded_arcs = {
          node.choosen,
          node.connections[node.choosen][i]};

      n.excluded_arcs.push_back(excluded_arcs);
      updateNode(&n);

      if (n.LB <= UP)
        tree.push(n);
    }
  }

  return UP;
}

int BnBRL::getChoosen(Node *node)
{
    int choosen = 0;
    int maxDegree = -999999999;
    for (size_t i = 0; i < this->dim; i++)
    {
        if(node->degrees[i] > maxDegree)
        {
            choosen = i;
            maxDegree = node->degrees[i];
        }
    }

    return choosen;
}

bool BnBRL::isFeasible(Node *node)
{

    for (size_t i = 0; i < this->dim; i++)
        if(node->degrees[i] != 2) return false;

    return true;
}


bool Node::operator<(const Node &node) const
{
    return this->LB > node.LB;
}
