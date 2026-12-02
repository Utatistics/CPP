#pragma once

#include <cmath>
#include <cstdint>

#include <string>
#include <optional>
#include <unordered_map>


enum class Side {
    Bid,
    Ask
};

struct Quote {
    std::string symbol;
    Side side;
    std::double_t price;
    std::uint64_t quantity;
    std::size_t seqno;
};

struct QuoteCache {
    std::double_t bid;
    std::uint64_t bidQuantity;
    std::double_t ask;
    std::uint64_t askQuantity;    
};


class MarketDataCache {
    using QuoteMap = std::unordered_map<std::string, Quote>;

public:

    bool update(const Quote& quote) {
        // input validation
        if (quote.side == Side::Bid && quote.seqno != m_bid_seq[quote.symbol] + 1) {
            return false;
        }
        if (quote.side == Side::Ask && quote.seqno != m_ask_seq[quote.symbol] + 1) {
            return false;
        }
        if (quote.price <= 0.0 || quote.quantity <= 0) { // invalid field
            return false;
        }

        // update seq no
        if (quote.side == Side::Bid) ++m_bid_seq[quote.symbol];
        if (quote.side == Side::Ask) ++m_ask_seq[quote.symbol];

        // cache quote
        if (quote.side == Side::Bid) {
            m_bid_map[quote.symbol] = quote;
        }
        else {
            m_ask_map[quote.symbol] = quote;
        }

        return true;
    }

    std::optional<QuoteCache> getSnapshot(std::string symbol) {
        if (m_bid_map.count(symbol) == 0 || m_ask_map.count(symbol) == 0) {
            return {};
        }
        else {
            QuoteCache qcache{
                m_bid_map[symbol].price,
                m_bid_map[symbol].quantity,
                m_ask_map[symbol].price,
                m_ask_map[symbol].quantity
            };

            return qcache;
        }
    }

    bool remove(std::string symbol) {
        if (m_bid_map.count(symbol) == 0 && m_ask_map.count(symbol) == 0) {
            return false;
        }

        if (m_bid_map.count(symbol) > 0) {
            m_bid_map.erase(symbol);
        }
        if (m_ask_map.count(symbol) > 0) {
            m_ask_map.erase(symbol);
        }
        return true;

    }

private:
    QuoteMap m_bid_map;
    QuoteMap m_ask_map;

    std::unordered_map<std::string, uint64_t> m_bid_seq;
    std::unordered_map<std::string, uint64_t> m_ask_seq;    

};
