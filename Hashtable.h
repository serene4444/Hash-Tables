// Serene Plummer | UNT ID: sp3155 | CSCE 2110 | Lab 10
#ifndef Hashtable_h
#define Hashtable_h

#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

const int CAPACITY = 11; // prime number to reduce collisions
const int EMPTY_KEY = -1; // sentinel value for empty slot
const int DELETED = -2; // sentinel value for deleted slot

// --- Record --------------------------------
struct Record {
    int key;
    std::string data;
    Record() : key(EMPTY_KEY), data("") {}
};

// --- Hash Table --------------------------------
class Table {
public:
    Table();

    // Insertion methods - one per collision strategy
    bool insert_linear(int key, const std::string& data);
    bool insert_quadratic(int key, const std::string& data);
    bool insert_double(int key, const std::string& data);
    bool insert_midsquare(int key, const std::string& data);

    // Lookup
    bool search(int key, std::string& data) const;

    // Debug utility
    void print() const;
    void clear();

    // Collision counter (reset per insertion batch)
    int collisions;

private:
    Record table[CAPACITY];

    // Hash functions
    int hash(int key) const;
    int hash2(int key) const; // for double hashing

    // Helper for midsquare method
    int midsquare_hash(int key) const;
};

#endif /* Hashtable_h */
#ifndef Hashtable_h
#define Hashtable_h

#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

const int CAPACITY = 11; // prime number to reduce collisions
const int EMPTY_KEY = -1; // sentinel value for empty slot
const int DELETED = -2; // sentinel value for deleted slot

// --- Record --------------------------------
struct Record {
    int key;
    std::string data;
    Record() : key(EMPTY_KEY), data("") {}
};

// --- Hash Table --------------------------------
class Table {
public:
    Table();

    // Insertion methods - one per collsion strategy
    bool insert_linear(int key, const std::string& data);
    bool insert_quadratic(int key, const std::string& data);
    bool insert_double(int key, const std::string& data);
    bool insert_midsquare(int key, const std::string& data);

    // Lookup
    bool search(int key, std::string& data) const;

    // Debug utility
    void print() const;
    void clear();

    // Collision counter (reset per insertion batch
    int collisions;

private:
    Record table[CAPACITY];

    // Hash functions
    int hash(int key) const;
    int hash2(int key) const; // for double hashing

    // Helper for midsquare method
    int midsquare_hash(int key) const;
};


#endif /* Hashtable_h */