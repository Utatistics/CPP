#include <cassert>
#include <iostream>
#include <string>
#include <utility>

#include "../src/Variant.hpp"

void testVariant() {
    // 1. Default construction
    Variant<int, std::string> v;

    assert(v.has_value());
    assert(v.index() == 0);
    assert(v.get<int>() == 0);

    // 2. Construction from the first alternative
    Variant<int, std::string> v1(42);

    assert(v1.has_value());
    assert(v1.index() == 0);
    assert(v1.get<int>() == 42);

    // 3. Construction from the second alternative
    Variant<int, std::string> v2(std::string("hello"));

    assert(v2.has_value());
    assert(v2.index() == 1);
    assert(v2.get<std::string>() == "hello");

    // 4. Assignment to the second alternative
    v1 = std::string("world");

    assert(v1.index() == 1);
    assert(v1.get<std::string>() == "world");

    // 5. Assignment back to the first alternative
    v1 = 100;

    assert(v1.index() == 0);
    assert(v1.get<int>() == 100);

    // 6. Accessing the wrong alternative
    bool exceptionThrown = false;

    try {
        v1.get<std::string>();
    }
    catch (const std::bad_variant_access&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    // 7. get_if: matching type
    auto* p = v1.get_if<int>();

    assert(p != nullptr);
    assert(*p == 100);

    // 8. get_if: non-matching type
    auto* q = v1.get_if<std::string>();

    assert(q == nullptr);

    // 9. Modifying the stored value through get_if
    *p = 200;

    assert(v1.get<int>() == 200);

    // 10. Copy construction
    Variant<int, std::string> v3(v2);

    assert(v3.index() == 1);
    assert(v3.get<std::string>() == "hello");

    // Modifying the copy must not modify the original
    v3.get<std::string>() = "modified";

    assert(v3.get<std::string>() == "modified");
    assert(v2.get<std::string>() == "hello");

    // 11. Copy assignment
    Variant<int, std::string> v4(999);

    v4 = v2;

    assert(v4.index() == 1);
    assert(v4.get<std::string>() == "hello");

    // 12. Move construction
    Variant<int, std::string> v5(std::move(v4));

    assert(v5.index() == 1);
    assert(v5.get<std::string>() == "hello");

    // 13. Move assignment
    Variant<int, std::string> v6(0);

    v6 = std::move(v5);

    assert(v6.index() == 1);
    assert(v6.get<std::string>() == "hello");

    // 14. Reset
    v6.reset();

    assert(!v6.has_value());

    // 15. Reuse after reset
    v6 = 777;

    assert(v6.has_value());
    assert(v6.index() == 0);
    assert(v6.get<int>() == 777);

    // 16. Reset an already empty variant
    v6.reset();
    v6.reset();

    assert(!v6.has_value());

    // 17. Assign a value after multiple type changes
    v6 = std::string("final");

    assert(v6.index() == 1);
    assert(v6.get<std::string>() == "final");

    v6 = 123;

    assert(v6.index() == 0);
    assert(v6.get<int>() == 123);

    std::cout << "Variant tests passed\n";
}

int main() {
    testVariant();
}