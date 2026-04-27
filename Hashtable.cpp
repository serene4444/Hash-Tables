// Serene Plummer | UNT ID: sp3155 | CSCE 2110 | Lab 10
#include "Hashtable.h"
#include <cmath>
#include <iomanip>
#include <iostream>

// --- Constructor --------------------------------
Table::Table() : collisions(0) {
    for (int i = 0; i < CAPACITY; ++i) {
        table[i].key = EMPTY_KEY;
        table[i].data = "";
    }
}

// --- Clear --------------------------------
void Table::clear() {
    collisions = 0;
    for (int i = 0; i < CAPACITY; i++) {
        table[i].key = EMPTY_KEY;
        table[i].data = "";
    }
}

// --- Hash functions --------------------------------
// Division method: h(k) = k mod CAPACITY
int Table::hash(int key) const {
    return key % CAPACITY;
}

// Secondary hash functions for double hashing
// must be non-zero and less than CAPACITY
// Formula: h2(k) = PRIME - (k mod PRIME), where PRIME is a prime < CAPACITY
int Table::hash2(int key) const {
    const int PRIME = 7; // prime less than CAPACITY
    return PRIME - (key % PRIME);
}

// ─── Mid-Square Hash ──────────────────────────────────────────────────────────
// Square the key, extract the middle digits, then mod by CAPACITY.
int Table::midsquare_hash(int key) const {
    long long squared = (long long)key * key;
    // Convert to string to extract middle digits
    std::string s = std::to_string(squared);
    int len = s.length();
    int mid = len / 2;
    // Extract up to 2 middle digits
    int start = (mid > 0) ? mid - 1 : 0;
    int end   = (mid < len - 1) ? mid + 1 : len - 1;
    std::string middle = s.substr(start, end - start + 1);
    int midVal = std::stoi(middle);
    return midVal % CAPACITY;
}
 
// ─── 1. Linear Probing ────────────────────────────────────────────────────────
// Probe sequence: (h(k) + i) mod CAPACITY, i = 0, 1, 2, ...
bool Table::insert_linear(int key, const std::string& data) {
    int home = hash(key);
    int idx  = home;
 
    for (int i = 0; i < CAPACITY; i++) {
        idx = (home + i) % CAPACITY;
        if (table[idx].key == EMPTY_KEY || table[idx].key == DELETED) {
            if (i > 0) {
                collisions++;
                std::cout << "  [Linear]     Collision on key " << key
                          << " at home=" << home
                          << " -> placed at index " << idx << "\n";
            }
            table[idx].key  = key;
            table[idx].data = data;
            return true;
        }
        if (table[idx].key == key) {
            // Duplicate — update
            table[idx].data = data;
            return true;
        }
    }
    std::cerr << "Table full (linear probing)!\n";
    return false;
}
 
// ─── 2. Quadratic Probing ─────────────────────────────────────────────────────
// Probe sequence: (h(k) + i^2) mod CAPACITY, i = 0, 1, 2, ...
bool Table::insert_quadratic(int key, const std::string& data) {
    int home = hash(key);
    int idx  = home;
 
    for (int i = 0; i < CAPACITY; i++) {
        idx = (home + i * i) % CAPACITY;
        if (table[idx].key == EMPTY_KEY || table[idx].key == DELETED) {
            if (i > 0) {
                collisions++;
                std::cout << "  [Quadratic]  Collision on key " << key
                          << " at home=" << home
                          << " -> placed at index " << idx << "\n";
            }
            table[idx].key  = key;
            table[idx].data = data;
            return true;
        }
        if (table[idx].key == key) {
            table[idx].data = data;
            return true;
        }
    }
    std::cerr << "Table full (quadratic probing)!\n";
    return false;
}
 
// ─── 3. Double Hashing ───────────────────────────────────────────────────────
// Probe sequence: (h1(k) + i * h2(k)) mod CAPACITY, i = 0, 1, 2, ...
bool Table::insert_double(int key, const std::string& data) {
    int home  = hash(key);
    int step  = hash2(key);
    int idx   = home;
 
    for (int i = 0; i < CAPACITY; i++) {
        idx = (home + i * step) % CAPACITY;
        if (table[idx].key == EMPTY_KEY || table[idx].key == DELETED) {
            if (i > 0) {
                collisions++;
                std::cout << "  [Double Hash] Collision on key " << key
                          << " at home=" << home
                          << ", step=" << step
                          << " -> placed at index " << idx << "\n";
            }
            table[idx].key  = key;
            table[idx].data = data;
            return true;
        }
        if (table[idx].key == key) {
            table[idx].data = data;
            return true;
        }
    }
    std::cerr << "Table full (double hashing)!\n";
    return false;
}
 
// ─── 4. Mid-Square Hashing ───────────────────────────────────────────────────
// Uses midsquare_hash() as the primary slot; falls back to linear probing
// on collision so that every slot remains reachable.
bool Table::insert_midsquare(int key, const std::string& data) {
    int home = midsquare_hash(key);
    int idx  = home;
 
    for (int i = 0; i < CAPACITY; i++) {
        idx = (home + i) % CAPACITY; // linear fallback
        if (table[idx].key == EMPTY_KEY || table[idx].key == DELETED) {
            if (i > 0) {
                collisions++;
                std::cout << "  [Mid-Square] Collision on key " << key
                          << " at home=" << home
                          << " -> placed at index " << idx << "\n";
            }
            table[idx].key  = key;
            table[idx].data = data;
            return true;
        }
        if (table[idx].key == key) {
            table[idx].data = data;
            return true;
        }
    }
    std::cerr << "Table full (mid-square hashing)!\n";
    return false;
}
 
// ─── Search ──────────────────────────────────────────────────────────────────
bool Table::search(int key, std::string& data) const {
    int home = hash(key);
    for (int i = 0; i < CAPACITY; i++) {
        int idx = (home + i) % CAPACITY;
        if (table[idx].key == EMPTY_KEY) return false;   // guaranteed not present
        if (table[idx].key == key) {
            data = table[idx].data;
            return true;
        }
    }
    return false;
}
 
// ─── Print table ──────────────────────────────────────────────────────────────
void Table::print() const {
    std::cout << "The hash table is:\n";
    std::cout << std::setw(5) << "Index"
              << std::setw(8) << "Key"
              << "   Data\n";
    std::cout << std::string(30, '-') << "\n";
    for (int i = 0; i < CAPACITY; i++) {
        std::cout << std::setw(5) << i
                  << std::setw(8) << (table[i].key == EMPTY_KEY ? "EMPTY"   :
                                      table[i].key == DELETED ? "DELETED" :
                                      std::to_string(table[i].key));
        if (table[i].key > 0)
            std::cout << "   " << table[i].data;
        std::cout << "\n";
    }
    std::cout << "\n";
}
 