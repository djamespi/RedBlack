#pragma once
#include <string>
using namespace std;

struct node {
    int elem;
    node* parent;
    string color;
    node* left;
    node* right;

};
