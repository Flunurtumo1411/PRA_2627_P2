#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        int nelem;
    BSNode<T>* root;

    // Busqueda
    BSNode<T>* search(BSNode<T>* n, T e) const;

    // Insercion
    BSNode<T>* insert(BSNode<T>* n, T e);

    // Recorrido inorden
    void print_inorder(std::ostream& out, BSNode<T>* n) const;

    // Eliminacion
    BSNode<T>* remove(BSNode<T>* n, T e);

    // Funciones auxiliares de eliminacion
    T max(BSNode<T>* n) const;
    BSNode<T>* remove_max(BSNode<T>* n);

    // Liberacion de memoria
    void delete_cascade(BSNode<T>* n);

    public:
        // Constructor
    BSTree();

    // Tamaño
    int size() const;

    // Busqueda
    T search(T e) const;

    // Operador []
    T operator[](T e) const;

    // Insercion
    void insert(T e);

    // Operador <<
    friend std::ostream& operator<<(std::ostream& out, const BSTree<T>& bst);

    // Eliminacion
    void remove(T e);

    // Destructor
    ~BSTree();
    
};

#endif
