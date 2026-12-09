#include <cassert>
#include <iostream>
#include <string>
#include <stdexcept>
#include <functional>

#include "../src/HashMap.hpp"

struct ConstantHash {
    std::size_t operator()(int) const {
        return 42;
    }
};

void testHashMapMethods() {

    HashMap<int, std::string> map;

    // Initially empty
    assert(map.size() == 0);
    assert(!map.contains(1));

    // Insert
    map.insert(1, "AAPL");
    map.insert(2, "MSFT");
    map.insert(3, "GOOG");

    assert(map.size() == 3);

    // Lookup
    assert(map.get(1) == "AAPL");
    assert(map.get(2) == "MSFT");
    assert(map.get(3) == "GOOG");

    // Update existing key
    map.insert(1, "NVDA");

    assert(map.get(1) == "NVDA");
    assert(map.size() == 3);

    // Contains
    assert(map.contains(1));
    assert(!map.contains(100));

    // Erase
    assert(map.erase(2));
    assert(!map.contains(2));
    assert(map.size() == 2);

    // Erase nonexistent key
    assert(!map.erase(999));
    assert(map.size() == 2);

    // Missing key throws
    bool thrown = false;

    try {
        map.get(999);
    }
    catch (const std::out_of_range&) {
        thrown = true;
    }

    assert(thrown);

    // Clear
    map.clear();

    assert(map.size() == 0);
    assert(!map.contains(1));

    // Reuse after clear
    map.insert(10, "EURUSD");

    assert(map.get(10) == "EURUSD");
    assert(map.size() == 1);

    // Different key/value types
    HashMap<std::string, double> prices;

    prices.insert("EURUSD", 1.085);
    prices.insert("USDJPY", 150.25);

    assert(prices.get("EURUSD") == 1.085);
    assert(prices.get("USDJPY") == 150.25);

    std::cout << "HashMap tests passed\n";
}

void testHashCollisions() {

    HashMap<int, std::string, ConstantHash> map;

    // Insert keys with identical hashes
    map.insert(1, "A");
    map.insert(2, "B");
    map.insert(3, "C");

    assert(map.size() == 3);

    // Lookup despite collisions
    assert(map.get(1) == "A");
    assert(map.get(2) == "B");
    assert(map.get(3) == "C");

    // Update colliding key
    map.insert(2, "BB");

    assert(map.get(2) == "BB");
    assert(map.size() == 3);

    // Erase colliding key
    assert(map.erase(2));
    assert(!map.contains(2));
    assert(map.size() == 2);

    // Other keys remain accessible
    assert(map.get(1) == "A");
    assert(map.get(3) == "C");

    // Insert after erase
    map.insert(4, "D");

    assert(map.get(4) == "D");
    assert(map.size() == 3);

    // Clear collision map
    map.clear();

    assert(map.size() == 0);

    std::cout << "Collision tests passed\n";
}

int testHashMap() {

    testHashMapMethods();
    testHashCollisions();

    std::cout << "All tests passed\n";

    return 0;
}