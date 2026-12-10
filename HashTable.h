#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"

#include "../../PRA_2627_P1/ListLinked.h"

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
	int max;
	ListLinked<TableEntry<V>>*table;
	int h(std::string key) const{
		int sum = 0;
		for (size_t i = 0; i < key.length(); i++){
			sum += static_cast<unsigned char>(key[i]);
		}
		return sum % max;
	}

    public:
    HashTable(int size) {
        if (size <= 0) {
            throw std::invalid_argument("HashTable size must be greater than 0.");
        }
        table = new ListLinked<TableEntry<V>>[size];
        n = 0;
        max = size;
    }

    ~HashTable() {
        delete[] table;
    }

    int capacity() const {
        return max;
    }

    V operator[](std::string key) const {
        int pos = h(key);
        TableEntry<V> target(key);
        int idx = table[pos].search(target);
        if (idx == -1) {
            throw std::runtime_error("Key '" + key + "' not found in HashTable.");
        }
        return table[pos].get(idx).value;
    }

    friend std::ostream& operator<<(std::ostream& out, const HashTable<V>& th) {
        out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
        for (int i = 0; i < th.max; ++i) {
            out << "Bucket " << i << ": " << th.table[i] << "\n";
        }
        return out;
    }


    void insert(std::string key, V value) override {
        int pos = h(key);
        TableEntry<V> entry(key, value);
        int idx = table[pos].search(entry);
        if (idx != -1) {
            throw std::runtime_error("Key '" + key + "' already exists in HashTable.");
        }
        table[pos].insert(0, entry);
        ++n;
    }

    V search(std::string key) const override {
        return (*this)[key];
    }

    V remove(std::string key) override {
        int pos = h(key);
        TableEntry<V> target(key);
        int idx = table[pos].search(target);
        if (idx == -1) {
            throw std::runtime_error("Key '" + key + "' not found in HashTable.");
        }
        V removed_value = table[pos].get(idx).value;
        table[pos].remove(idx);
        --n;
        return removed_value;
    }

    int entries() const override {
        return n;
    }  
      
};

#endif
