#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"
#include "../PRA_2627_P1/ListLinked.h"
using namespace std;

template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;

        int h(string key) {
            int sum = 0;
            for (int i = 0; i < key.length(); i++) {
                sum += int(key.at(i));
            }
            return sum % max;
        }

    public:
        HashTable(int size) {
            n = 0;
            max = size;
            table = new ListLinked<TableEntry<V>>[size];
        }

        ~HashTable() {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        void insert(string key, V value) override {
            int pos = h(key);
            TableEntry<V> entry(key, value);
            
            if (table[pos].search(entry) != -1) {
                throw runtime_error("Key '" + key + "' ya existe");
            }
            
            table[pos].prepend(entry);
            n++;
        }

        V search(string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            int idx = table[pos].search(entry);
            
            if (idx == -1) {
                throw runtime_error("Key '" + key + "' no encontrada");
            }
            
            return table[pos].get(idx).value;
        }

        V remove(string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            int idx = table[pos].search(entry);
            
            if (idx == -1) {
                throw runtime_error("Key '" + key + "' no encontrada");
            }
            
            TableEntry<V> removed = table[pos].remove(idx);
            n--;
            return removed.value;
        }

        int entries() override {
            return n;
        }

        V operator[](string key) {
            return search(key);
        }

        friend ostream& operator<<(ostream &out, const HashTable<V> &th) {
            out << "HashTable [Entradas: " << th.n << ", Capacidad: " << th.max << "]\n";
            out << "==============\n\n";
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==\n\n";
                out << "List => " << th.table[i] << "\n\n";
            }
            out << "==============\n";
            return out;
        }
};

#endif
