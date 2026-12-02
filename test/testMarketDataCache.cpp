
#include <cassert>
#include <iostream>

#include "../src/MarketDataCache.hpp"

void testMarketDataCache() {
    MarketDataCache cache;

    // No data initially
    assert(!cache.getSnapshot("EURUSD").has_value());

    // Initial bid and ask
    assert(cache.update({"EURUSD", Side::Bid, 1.1000, 100, 1}));
    assert(!cache.getSnapshot("EURUSD").has_value());

    assert(cache.update({"EURUSD", Side::Ask, 1.1002, 200, 1}));

    auto quote = cache.getSnapshot("EURUSD");
    assert(quote.has_value());
    assert(quote->bid == 1.1000);
    assert(quote->bidQuantity == 100);
    assert(quote->ask == 1.1002);
    assert(quote->askQuantity == 200);

    // Update bid only
    assert(cache.update({"EURUSD", Side::Bid, 1.1001, 150, 2}));

    quote = cache.getSnapshot("EURUSD");
    assert(quote.has_value());
    assert(quote->bid == 1.1001);
    assert(quote->bidQuantity == 150);
    assert(quote->ask == 1.1002);
    assert(quote->askQuantity == 200);

    // Reject stale bid update
    assert(!cache.update({"EURUSD", Side::Bid, 1.0999, 500, 2}));

    quote = cache.getSnapshot("EURUSD");
    assert(quote->bid == 1.1001);
    assert(quote->bidQuantity == 150);

    // Reject invalid price
    assert(!cache.update({"EURUSD", Side::Bid, 0.0, 100, 3}));
    assert(!cache.update({"EURUSD", Side::Ask, -1.0, 100, 2}));

    // Reject invalid quantity
    assert(!cache.update({"EURUSD", Side::Bid, 1.1000, 0, 3}));

    // Invalid updates should not modify existing data
    quote = cache.getSnapshot("EURUSD");
    assert(quote->bid == 1.1001);
    assert(quote->ask == 1.1002);

    // Ask can be updated independently
    assert(cache.update({"EURUSD", Side::Ask, 1.1005, 250, 2}));

    quote = cache.getSnapshot("EURUSD");
    assert(quote->bid == 1.1001);
    assert(quote->ask == 1.1005);
    assert(quote->askQuantity == 250);

    // Different instrument
    assert(cache.update({"GBPUSD", Side::Ask, 1.2702, 300, 1}));
    assert(!cache.getSnapshot("GBPUSD").has_value());

    assert(cache.update({"GBPUSD", Side::Bid, 1.2700, 400, 1}));

    auto gbpQuote = cache.getSnapshot("GBPUSD");
    assert(gbpQuote.has_value());
    assert(gbpQuote->bid == 1.2700);
    assert(gbpQuote->ask == 1.2702);

    // Instruments must maintain independent sequence numbers
    assert(cache.update({"GBPUSD", Side::Bid, 1.2701, 500, 2}));
    assert(!cache.update({"EURUSD", Side::Bid, 1.1002, 200, 2}));

    gbpQuote = cache.getSnapshot("GBPUSD");
    assert(gbpQuote->bid == 1.2701);

    quote = cache.getSnapshot("EURUSD");
    assert(quote->bid == 1.1001);

    // Removing an instrument
    assert(cache.remove("EURUSD"));
    assert(!cache.getSnapshot("EURUSD").has_value());

    // Removing a nonexistent instrument
    assert(!cache.remove("USDJPY"));

    // Removing another instrument
    assert(cache.remove("GBPUSD"));
    assert(!cache.getSnapshot("GBPUSD").has_value());

    std::cout << "MarketDataCache tests passed\n";
}
