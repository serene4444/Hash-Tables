// Serene Plummer | UNT ID: sp3155 | CSCE 2110 | Lab 10
// Tests all four collision-resolution strategies with the same dataset
// Keys are chosen dilberately so that at least two pairs collide under 
// the primary divison hash h(k) = k mod 11

#include "Hashtable.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <utility>

// --- Helper: run one strategy ----------------------------------
void run_strategy(Table& t, 
            const std::string& label,
            const std::vector<std::pair<int, std::string>>& data,
            bool (Table::*insertFn)(int, const std::string&))

{
    std::cout << "\n" << std::string(55, '=') << "\n";
    std::cout << " Strategy: " << label << "\n";
    std::cout << std::string(55, '=') << "\n";
    
    t.clear();

    for (auto& [key, val] : data){
        std::cout << "Inserting key=" << key << " (data=\"" << val << "\")\n";
        (t.*insertFn)(key, val);
    }

    std::cout << "\nTotal collision: " << t.collisions << "\n\n";
    t.print();
}

// --- Main: test all strategies --------------------------------
int main() {
        // Dataset -- CAPACITY = 11, so h(k) = k mod 11
        //
        // Key | k mod 11 | Note 
        // --- | -------- | ------------------------------------
        // 15  |    4     | first occupant of slot 4
        // 26  |    4     | collides with 15 (same slot)
        // 38  |    5     | first occupant of slot 5
        // 49  |    5     | collides with 38 (same slot)
        // 72  |    6     | no collision
        // 83  |    6     | collides with 72 (same slot)
        // 10  |    10    | no collision
        // 21  |    10    | collides with 10 (same slot)
        // 7   |    7     | no collision
        // 3   |    3     | no collision
        // 30  |    8     | no collision 

        std::vector<std::pair<int,std::string>> dataset = {
            {15, "Alice"},
            {26, "Bob"},       // collides with 15
            {38, "Carol"},
            {49, "Dave"},      // collides with 38
            {72, "Eve"},
            {83, "Frank"},     // collides with 72
            {10, "Grace"},
            {21, "Heidi"},     // collides with 10
            { 7, "Ivan"},
            { 3, "Judy"},
            {30, "Mallory"}
    };

    Table t;

    // -- 1. Linear Probing
    run_strategy(t, "1. Linear Probing", dataset, &Table::insert_linear);

    // -- 2. Quadratic Probing
    run_strategy(t, "2. Quadratic Probing", dataset, &Table::insert_quadratic);

    // -- 3. Double Hashing
    run_strategy(t, "3. Double Hashing", dataset, &Table::insert_double);

    // -- 4. Mid-Square Hashing
    run_strategy(t, "4. Mid-Square Hashing", dataset, &Table::insert_midsquare);

    std::cout << std::string(55, '=') << "\n";
    std::cout << " All strategies tested.\n";
    std::cout << std::string(55, '=') << "\n";

    return 0;
}
    