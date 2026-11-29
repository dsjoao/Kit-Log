#include "BnBRL.hpp"
#include <cassert>
#include <cstring>
#include <queue>
#include <stack>
#include <vector>

BnBRL::BnBRL(Data& data_, int modeBnB, int UBRelax) {
  this->data = &data_;
  this->UBRelax = UBRelax;

  assert((this->data != NULL) && "erro iniciando data");

  this->data->read();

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



  node->choosen  = getChoosen(node);
  node->feasible = isFeasible(node);

  ;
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
  double UP = this->UBRelax + 1;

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

    for (size_t i = 0; i < node.subtours[node.choosen].size() - 1; i++) {
        Node n = node;
      n.excluded_arcs = node.excluded_arcs;

      std::pair<int, int> excluded_arcs = {
          node.subtours[node.choosen][i],
          node.subtours[node.choosen][i + 1]};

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
  double UP = this->UBRelax + 1;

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


    for (size_t i = 0; i < node.subtours[node.choosen].size() - 1; i++) {
        Node n;
      n.excluded_arcs = node.excluded_arcs;

      std::pair<int, int> excluded_arcs = {
          node.subtours[node.choosen][i],
          node.subtours[node.choosen][i + 1]};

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
  double UP = this->UBRelax + 1;

  while (!tree.empty()) {
    auto node = tree.top();
    tree.pop();

    if(node.LB > UP) continue;

    if (node.feasible) {
      if (node.LB < UP)
        UP = node.LB;
      continue;
    }

    for (size_t i = 0; i < node.subtours[node.choosen].size() - 1; i++) {
      struct Node n;
      n.excluded_arcs = node.excluded_arcs;

      std::pair<int, int> excluded_arcs = {
          node.subtours[node.choosen][i],
          node.subtours[node.choosen][i + 1]};

      n.excluded_arcs.push_back(excluded_arcs);
      updateNode(&n);

      if (n.LB <= UP)
        tree.push(n);
    }
  }

  return UP;
}

int BnBRL::getChoosen(Node *node) {

  int min_idx = 0, min_size = node->subtours[0].size();
  for (int i = 1; i < node->subtours.size(); i++) {
    if (node->subtours[i].size() < min_size) {
      min_idx = i;
      min_size = node->subtours[i].size();
    }
  }

  return min_idx;
}

bool BnBRL::isFeasible(Node *node) { return node->subtours.size() == 1; }

bool Node::operator<(const Node &node) const
{
    return this->LB > node.LB;
}
