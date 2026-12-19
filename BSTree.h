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
    BSNode<T>* search(BSNode<T>* n, T e) const{
	if (n == nullptr) {
            throw std::runtime_error("Elemento no encontrado");
        }
        else if (n->elem < e) {
            return search(n->right, e);
        }
        else if (n->elem > e) {
            return search(n->left, e);
        }
        else {
            return n;
        }
    }

    // Insercion
    BSNode<T>* insert(BSNode<T>* n, T e){
	if (n == nullptr) {
            BSNode<T>* nuevo = new BSNode<T>(e);
            nelem++;
            return nuevo;
        }
        else if (n->elem == e) {
            throw std::runtime_error("Elemento duplicado");
        }
        else if (n->elem < e) {
            n->right = insert(n->right, e);
        }
        else {
            n->left = insert(n->left, e);
        }

        return n;

    // Recorrido inorden
    void print_inorder(std::ostream& out, BSNode<T>* n) const{
    	if (n != nullptr) {
            print_inorder(out, n->left);
            out << n->elem << " ";
            print_inorder(out, n->right);
        }
    }

    // MAXIMO DEL SUBARBOL
    T max(BSNode<T>* n) const {
        if (n == nullptr) {
            throw std::runtime_error("Elemento no encontrado");
        }
        else if (n->right != nullptr) {
            return max(n->right);
        }
        else {
            return n->elem;
        }
    }

      // ELIMINAR MAXIMO DEL SUBARBOL
    BSNode<T>* remove_max(BSNode<T>* n) {
        if (n->right == nullptr) {
            BSNode<T>* aux = n->left;
            delete n;
            return aux;
        }
        else {
            n->right = remove_max(n->right);
            return n;
        }
    }
    
    // Eliminacion
    BSNode<T>* remove(BSNode<T>* n, T e){
	if (n == nullptr) {
            throw std::runtime_error("Elemento no encontrado");
        }
        else if (n->elem < e) {
            n->right = remove(n->right, e);
        }
        else if (n->elem > e) {
            n->left = remove(n->left, e);
        }
        else {
            if (n->left != nullptr && n->right != nullptr) {
                n->elem = max(n->left);
                n->left = remove_max(n->left);
            }
            else {
                BSNode<T>* aux = n;

                if (n->left != nullptr) {
                    n = n->left;
                }
                else {
                    n = n->right;
                }

                delete aux;
            }

            nelem--;
        }

        return n;
    }



    // Liberacion de memoria
    void delete_cascade(BSNode<T>* n){
	if (n != nullptr) {
            delete_cascade(n->left);
            delete_cascade(n->right);
            delete n;
        }
    }

    public:

    // CONSTRUCTOR
    BSTree() {
        root = nullptr;
        nelem = 0;
    }

    // TAMAÑO
    int size() const {
        return nelem;
    }

    // BUSQUEDA
    T search(T e) const {
        return search(root, e)->elem;
    }

    // OPERADOR []
    T operator[](T e) const {
        return search(e);
    }

    // INSERCION
    void insert(T e) {
        root = insert(root, e);
    }

    // OPERADOR <<
    friend std::ostream& operator<<(std::ostream& out, const BSTree<T>& bst) {
        bst.print_inorder(out, bst.root);
        return out;
    }

    // ELIMINACION
    void remove(T e) {
        root = remove(root, e);
    }

    // DESTRUCTOR
    ~BSTree() {
        delete_cascade(root);
    }
    
};

#endif
