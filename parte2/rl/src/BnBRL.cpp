#include "BnBRL.hpp"
#include "rl.hpp"
#include <cassert>
#include <cstring>
#include <queue>
#include <stack>
#include <vector>

BnBRL::BnBRL(Data& data_, int modeBnB, double heuristic) {
  this->data = &data_;
  this->heuristic = heuristic;

  assert((this->data != NULL) && "erro iniciando data");

  this->data->read();

  this->relax = rl(heuristic, data_);

  this->dim = data->getDimension();

  this->cost = new double *[dim];
  for (int i = 0; i < dim; i++) {
    cost[i] = new double[dim];
    for (int j = 0; j < dim; j++) {
      cost[i][j] = data->getDistance(i + 1, j + 1);
    }
  }
  this->Bstrat = modeBnB;
}


void BnBRL::updateNode(Node *node) {



  for (int i = 0; i < dim; i++) {
    for (int j = 0; j < dim; j++) {
      this->cost[i][j] = data->getDistance(i + 1, j + 1);
    }
  }

  for (auto &var : node->excluded_arcs)
      this->cost[var.first - 1][var.second - 1] = 99999999;

  node->LB       = this->relax.getLB(this->cost);

  node->degrees = this->relax.degrees;
  node->choosen  = getChoosen(node);
  node->feasible = isFeasible(node);

  this->relax.degrees.clear();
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

    for (size_t i = 0; i < node.degrees[node.choosen].size() - 1; i++) {
        Node n = node;
        n.excluded_arcs = node.excluded_arcs;

      std::pair<int, int> excluded_arcs = {
          node.choosen,
          node.degrees[node.choosen][i]};

      n.excluded_arcs.push_back(excluded_arcs);
      updateNode(&n);

      if (n.LB <= UP)
        tree.push(n);
    }
  }

  return UP;
}

int BnBRL::solve(std::stack<Node> &tree)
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


    for (size_t i = 0; i < node.degrees[node.choosen].size() - 1; i++) {
        Node n = node;
        n.excluded_arcs = node.excluded_arcs;

      std::pair<int, int> excluded_arcs = {
          node.choosen,
          node.degrees[node.choosen][i]};

      n.excluded_arcs.push_back(excluded_arcs);
      updateNode(&n);

      if (n.LB <= UP)
        tree.push(n);
    }
  }
  return UP;
}


int BnBRL::solve(std::priority_queue<Node> &tree) {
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

    for (size_t i = 0; i < node.degrees[node.choosen].size() - 1; i++) {
        Node n = node;
        n.excluded_arcs = node.excluded_arcs;

      std::pair<int, int> excluded_arcs = {
          node.choosen,
          node.degrees[node.choosen][i]};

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
    int high = -999999999;
    for (auto &var : this->relax.degrees)
    {
        if(var.second.size() > high)
            high = var.first;
    }

    return high;
}

bool BnBRL::isFeasible(Node *node)
{

    for (auto &var : this->relax.degrees)
    {
        if(var.second.size() != 2) return false;
    }

    return true;
}

bool Node::operator<(const Node &node) const
{
    return this->LB > node.LB;
}
