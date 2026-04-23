#include <iostream>
#include <cstdlib>
#include "bintree.hpp"

using namespace std;

class RBTree : public BinTree {
    node* root;
    int size;

public:
    RBTree() {
        root = NULL;
        size = 0;
    }

    void restructure(node* n) {
        node* par = n->parent;
        bool ptoc_right;
        if (par->right == n) {
            ptoc_right = true;
        } else {
            ptoc_right = false;
        }

        node* gp = par->parent;
        bool gtop_right;
        if (gp->right == par) {
            gtop_right = true;
        } else {
            gtop_right = false;
        }

        if (gtop_right && ptoc_right) {
            zigleft(par);
            cout << "ZIGLEFT " << par->elem << endl;
            par->color = "black";
            gp->color = "red";
            n->color = "red";
        } else if (!gtop_right && !ptoc_right) {
            zigright(par);
            cout << "ZIGRIGHT " << par->elem << endl;
            par->color = "black";
            gp->color = "red";
            n->color = "red";
        } else if (gtop_right && !ptoc_right) {
            zigright(n);
            zigleft(n);
            cout << "ZIGZAGLEFT" << n->elem << endl;
            n->color = "black";
            gp->color = "red";
            par->color = "red";
        } else {
            zigleft(n);
            zigright(n);
            cout << "ZIGZAGRIGHT" << n->elem << endl;
            n->color = "black";
            gp->color = "red";
            par->color = "red";
        }


    }

    node* recolor(node* n) {
        node* par = n->parent;
        node* gp = par->parent;
        node* uncle = sibling(par);

        par->color = "black";
        uncle->color = "black";
        if (gp == root) {
            gp->color = "black";
        } else {
            gp->color = "red";
        }

        return gp;
    }

    node* sibling(node* n) {
        node* par = n->parent;
        if (!par) {
            return NULL;
        }
        if (par->left == n) {
            if (par->right == NULL) {
                return NULL;
            }
            return par->right;
        }
        if (par->left == NULL) {
            return NULL;
        }
        return par->left;

    }

    void rebalance(node* n) {
        while (n->color == "red" && n->parent->color == "red") {
            cout << "DOUBLE RED!!!" << endl;
            print();
            node* par = n->parent;
            if (sibling(par) == NULL) {
                restructure(n);
            } else if (sibling(par)->color == "red") {
                n = recolor(n);
                if (n->parent == NULL) {
                    break;
                }

            } else {
                restructure(n);
            }
        }
    }

    void zigleft(node* y) override {
        node* x = y->parent;
        node* T2 = y->left;

        if (x == root) {
            root = y;
            y->parent = NULL;
        } else {
            node* par = x->parent;
            if (par->left == x) {
                par->left = y;
            } else {
                par->right = y;
            }
            y->parent = par;
        }

        x->parent = y;
        y->left = x;

        if (T2) {
            T2->parent = x;
            x->right = T2;
        } else {
            x->right = NULL;
        }
    }

    void zigright(node* x) override {
        node* y = x->parent;
        node* T2 = x->right;

        if (y == root) {
            root = x;
            x->parent = NULL;
        } else {
            node* par = y->parent;
            if (par->left == y) {
                par->left = x;
            } else {
                par->right = x;
            }
            x->parent = par;
        }

        y->parent = x;
        x->right = y;

        if (T2) {
            T2->parent = y;
            y->left = T2;
        } else {
            y->left = NULL;
        }
    }


    int insert(int num) override {
        node* n = new node();
        n->elem = num;

        if (root == NULL) {
            n->color = "black";
            root = n;
            size++;
            return num;
        }

        node* curr = root;
        node* prev = NULL;
        while (curr) {
            if (curr->elem == num) {
                return 0;
            }
            if (curr->elem > num) {
                prev = curr;
                curr = curr->left;
            } else {
                prev = curr;
                curr = curr->right;
            }
        }

        n->color = "red";
        n->parent = prev;
        if (prev->elem > num) {
            prev->left = n;
        } else {
            prev->right = n;
        }
        rebalance(n);

        size++;
        return num;
    }
    int remove(int num) override {

        return 0;
    }

    node* search(int num) override {

    }

    void printRecursive(node* curr, string indent, bool last) {
        if (curr != NULL) {
            cout << indent;
            if (last) {
                cout << "R----";
                indent += "   ";
            } else {
                cout << "L----";
                indent += "|  ";
            }
            cout << curr->elem << " - " << curr->color << endl;
            printRecursive(curr->left, indent, false);
            printRecursive(curr->right, indent, true);
        }
    }

    void print() {
        if (root) {
            cout << "Size: " << size << endl;
            printRecursive(root, "", true);
        } else {
            cout << "Tree is empty." << endl;
        }
    }

};
