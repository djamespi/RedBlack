#include <iostream>
#include "rbtree.h"

using namespace std;

int main() {
    BinTree* tree = new RBTree();
    int value, res;
    char choice;

    do {
        cout << "Op: ";
        cin >> choice;

        switch (choice) {
            case 'i':
                cin >> value;
                res = tree->insert(value);
                if(res != 0){
                    cout << "Inserted " << value << endl;
                } else {
                    cout << value << " already in the tree" << endl;
                }

                break;
            case 'r':
                cin >> value;
                res = tree->remove(value);
                if(res == 0){
                    cout << value << " not found!" << endl;
                } else {
                    cout << "Removed " << value << endl;
                }
                break;
            case 'p':
                tree->print();
                break;
            case 'x':
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 'x');

    return 0;
}