#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;

    public:
        // CONSTRUCTOR
    BSTreeDict() {
        tree = new BSTree<TableEntry<V>>();
    }

    // DESTRUCTOR
    ~BSTreeDict() {
        delete tree;
    }

    // NUMERO DE ELEMENTOS
    int entries() const {
        return tree->size();
    }

    // INSERCION
    void insert(std::string key, V value) {
        TableEntry<V> entry(key, value);
        tree->insert(entry);
    }

    // BUSQUEDA
    V search(std::string key) const {
        TableEntry<V> entry(key);
        return tree->search(entry).value;
    }

    // ELIMINACION
    void remove(std::string key) {
        TableEntry<V> entry(key);
        tree->remove(entry);
    }

    // OPERADOR []
    V operator[](std::string key) {
        return search(key);
    }

    // OPERADOR <<
    friend std::ostream& operator<<(std::ostream& out,
                                    const BSTreeDict<V>& bs) {
        out << *(bs.tree);
        return out;
    }
        
};

#endif
