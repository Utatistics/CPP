
#include <cassert>
#include <iostream>
#include <stdexcept>

#include "../src/MarketDataCompressor.hpp"

void testMarketDataCompressor() {
    // 1. Basic symbol frequencies
    {
        MarketDataCompressor msg("A3B2C");
        auto freq = msg.frequencies();

        assert(freq.at('A') == 3);
        assert(freq.at('B') == 2);
        assert(freq.at('C') == 1);
        assert(freq.size() == 3);
    }

    // 2. Implicit repetition count
    {
        MarketDataCompressor msg("ABC");

        auto freq = msg.frequencies();

        assert(freq.at('A') == 1);
        assert(freq.at('B') == 1);
        assert(freq.at('C') == 1);
    }

    // 3. Multi-digit repetition counts
    {
        MarketDataCompressor msg("A12B25");

        auto freq = msg.frequencies();

        assert(freq.at('A') == 12);
        assert(freq.at('B') == 25);
    }

    // 4. Repeated symbols must accumulate
    {
        MarketDataCompressor msg("A3B2A4");

        auto freq = msg.frequencies();

        assert(freq.at('A') == 7);
        assert(freq.at('B') == 2);
    }

    // 5. Basic group multiplier
    {
        MarketDataCompressor msg("(AB)3");

        auto freq = msg.frequencies();

        assert(freq.at('A') == 3);
        assert(freq.at('B') == 3);
    }

    // 6. Nested groups
    {
        MarketDataCompressor msg("(A2(B3)2)3");

        auto freq = msg.frequencies();

        assert(freq.at('A') == 6);
        assert(freq.at('B') == 18);
    }

    // 7. Multi-digit group multiplier
    {
        MarketDataCompressor msg("(AB)12");

        auto freq = msg.frequencies();

        assert(freq.at('A') == 12);
        assert(freq.at('B') == 12);
    }

    // 8. Nested groups with repeated symbols
    {
        MarketDataCompressor msg("(A(B2)3)2");

        auto freq = msg.frequencies();

        assert(freq.at('A') == 2);
        assert(freq.at('B') == 12);
    }

    // 9. Empty groups
    {
        MarketDataCompressor msg("()5");

        auto freq = msg.frequencies();

        assert(freq.empty());
    }

    // 10. Equivalence despite different ordering
    {
        MarketDataCompressor lhs("A2B3");
        MarketDataCompressor rhs("B3A2");

        assert(lhs.equivalentTo(rhs));
    }

    // 11. Equivalence despite different encoding structures
    {
        MarketDataCompressor lhs("(AB)3");
        MarketDataCompressor rhs("A3B3");

        assert(lhs.equivalentTo(rhs));
    }

    // 12. Non-equivalent messages
    {
        MarketDataCompressor lhs("A3B2");
        MarketDataCompressor rhs("A2B3");

        assert(!lhs.equivalentTo(rhs));
    }

    // 13. Nested equivalence
    {
        MarketDataCompressor lhs("(A2(B3)2)3");
        MarketDataCompressor rhs("A6B36");

        assert(lhs.equivalentTo(rhs));
    }

    // 14. Invalid characters
    {
        bool thrown = false;

        try {
            MarketDataCompressor msg("A3#B2");
        } catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 15. Unmatched parentheses
    {
        bool thrown = false;

        try {
            MarketDataCompressor msg("(A2B3");
        } catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 16. Invalid multiplier placement
    {
        bool thrown = false;

        try {
            MarketDataCompressor msg("A2)3");
        } catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 17. Zero repetition count
    {
        bool thrown = false;

        try {
            MarketDataCompressor msg("A0");
        } catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    // 18. Empty input
    {
        bool thrown = false;

        try {
            MarketDataCompressor msg("");
        } catch (const std::invalid_argument&) {
            thrown = true;
        }

        assert(thrown);
    }

    std::cout << "MarketDataCompressor tests passed\n";
}
