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
            par->is_red = false;
            gp->is_red = true;
            n->is_red = true;
        } else if (!gtop_right && !ptoc_right) {
            zigright(par);
            cout << "ZIGRIGHT " << par->elem << endl;
            par->is_red = false;
            gp->is_red = true;
            n->is_red = true;
        } else if (gtop_right && !ptoc_right) {
            zigright(n);
            zigleft(n);
            cout << "ZIGZAGLEFT" << n->elem << endl;
            n->is_red = false;
            gp->is_red = true;
            par->is_red = true;
        } else {
            zigleft(n);
            zigright(n);
            cout << "ZIGZAGRIGHT" << n->elem << endl;
            n->is_red = false;
            gp->is_red = true;
            par->is_red = true;
        }


    }

    node* recolor(node* n) {
        node* par = n->parent;
        node* gp = par->parent;
        node* uncle = sibling(par);

        par->is_red = false;
        uncle->is_red = false;
        if (gp == root) {
            gp->is_red = false;
        } else {
            gp->is_red = true;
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
        while (n->is_red && n->parent->is_red) {
            cout << "DOUBLE RED!!!" << endl;
            print();
            node* uncle = sibling(n->parent);
            if (uncle == NULL) {
                restructure(n);
                break;
            }
            if (uncle->is_red) {
                n = recolor(n);
            } else {
                restructure(n);
                break;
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
            n->is_red = false;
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

        n->is_red = true;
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

    void removeNode(node* n) {
        if (n->is_red) {
            cout << "Removed node is RED (just remove)" << endl;
            // do nothing
            node* par = n->parent;
            if (par->right == n) {
                par->right = NULL;
            } else {
                par->left = NULL;
            }
        } else if (n->left || n->right) {
            cout << "Removed node is BLACK w/ RED CHILD" << endl;
            node* child = n->left ? n->left : n->right;
            if (n == root) {
                root = child;
                child->parent = NULL;
                child->is_red = false;
            } else {
                node* par = n->parent;
                if (par->right == n) {
                    par->right = child;
                } else {
                    par->left = child;
                }
                child->parent = par;
                child->is_red = false;
            }
        } else {
            double_black_remedy(n);
            return;
        }
        delete n;
    }

    bool remove(int num) override {
        node* curr = root;
        while(curr) {
            if (curr->elem == num) {
                break;
            }
            if (curr->elem > num) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }

        if (!curr) {
            return false;
        }

        if (curr->left && curr->right) {
            node* temp = curr;
            curr = curr->right;
            while (curr->left) {
                curr = curr->left;
            }
            temp->elem = curr->elem;
        }

        if (curr == root) {
            root = NULL;
            delete curr;

        } else {
            removeNode(curr);
        }

        size--;
        return true;
    }

    void double_black_remedy(node* n) {
        node* db = n;
        while (db != root) {
            node* sib = sibling(db);
            if (sib->is_red) {
                cout << "DOUBLE BLACK!!! Sibling is RED" << endl;
                rotate(db, sib);
                return;
            }
            bool* colorArr = childrenColor(sib);
            if (!colorArr[0] && !colorArr[1]) {
                cout << "DOUBLE BLACK!!! Sibling is BLACK w/ BLACK CHILD" << endl;
                db = recolor_r(db, sib);
                if (db) {
                    continue;
                }
                return;
            }
            cout << "DOUBLE BLACK!!! Sibling is BLACK w/ RED CHILD" << endl;
            restruct_r(db, sib);
            return;
        }
    }

    bool* childrenColor(node* n) {
        bool* arr = new bool[2];
        if (n->left) {
            if (n->left->is_red) {
                arr[0] = true;
            } else {
                arr[0] = false;
            }
        } else {
            arr[0] = false;
        }

        if (n->right) {
            if (n->right->is_red) {
                arr[1] = true;
            } else {
                arr[1] = false;
            }
        } else {
            arr[1] = false;
        }

        return arr;
    }

    void zigzagleft(node* n) {
        zigright(n);
        zigleft(n);
    }

    void zigzagright(node* n) {
        zigleft(n);
        zigright(n);
    }

    void restruct_r(node* db, node* sib) {
        node* par = sib->parent;

        bool par_is_red = par->is_red;

        bool ptos_right;
        bool* dbChildren = childrenColor(db);
        if (par->right == sib) {
            ptos_right = true;
            if (!dbChildren[0] && !dbChildren[1]) {
                par->left = NULL;
                delete db;
            }
        } else {
            ptos_right = false;
            if (!dbChildren[0] && !dbChildren[1]) {
                par->right = NULL;
                delete db;
            }
        }


        bool* color = childrenColor(sib);
        node * child;
        if (color[0] && color[1]) {
            child = ptos_right ? sib->right : sib->left;
        } else {
            child = color[0] ? sib->left : sib->right;
        }
        if (ptos_right) {
            if (sib->right == child) {
                zigleft(sib);
                sib->is_red = par_is_red;
                par->is_red = false;
                child->is_red = false;

            } else {
                zigzagleft(child);
                child->is_red = par_is_red;
                sib->is_red = false;
                par->is_red = false;
            }
        } else {
            if (sib->right == child) {
                zigzagright(child);
                child->is_red = par_is_red;
                sib->is_red = false;
                par->is_red = false;
            } else {
                zigright(sib);
                sib->is_red = par_is_red;
                par->is_red = false;
                child->is_red = false;
            }
        }

    }

    node* recolor_r(node* db, node* sib) {
        node* par = sib->parent;
        bool* color = childrenColor(db);
        if (par->right == sib) {
            if (!color[0] && !color[1]) {
                par->left = NULL;
                delete db;
            }
        } else {
            if (!color[0] && !color[1]) {
                par->right = NULL;
                delete db;
            }
        }

        if (par->is_red) {
            sib->is_red = true;
            par->is_red = false;
            return NULL;
        }
        sib->is_red = true;
        return par;

    }

    void rotate(node* db, node* sib) {
        node* par = sib->parent;
        bool ptoc_right;
        bool* dbColor = childrenColor(db);
        if (par->right == sib) {
            ptoc_right = true;
            if (!dbColor[0] && !dbColor[1]) {
                par->left = NULL;
                delete db;
            }
        } else {
            ptoc_right = false;
            if (!dbColor[0] && !dbColor[1]) {
                par->right = NULL;
                delete db;
            }
        }
        if (ptoc_right) {
            zigleft(sib);
            sib->is_red = false;
            par->is_red = true;
        } else {
            zigright(sib);
            sib->is_red = false;
            par->is_red = true;
        }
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
            cout << curr->elem << " - " << (curr->is_red ? "red" : "black") << endl;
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

// i 50 i 25 i 75 i 15 i 35 i 65 i 90 i 10 i 85 i 80 i 78
// r 10 r 78
// r 15
