#include "orderbook/order_book.hpp"

namespace ob {

// ---------------------------------------------------------------------------
// Piece 1: skeleton only.
//
// best_bid / best_ask are real (they just read the front of each map, which is
// the best price thanks to the comparators). submit / cancel are stubs that we
// implement in the next pieces. They compile and link so you can build and run
// tests against the shape of the API today.
// ---------------------------------------------------------------------------

std::optional<Price> OrderBook::best_bid() const {
    if (bids_.empty()) return std::nullopt;
    return bids_.begin()->first;  // greater<> => first key is the highest bid
}

std::optional<Price> OrderBook::best_ask() const {
    if (asks_.empty()) return std::nullopt;
    return asks_.begin()->first;  // less<> => first key is the lowest ask
}

std::vector<Trade> OrderBook::submit(const Order& /*order*/) {
    // Matching logic arrives in the next pieces (buy-side first).
    return {};
}

bool OrderBook::cancel(OrderId /*id*/) {
    // Cancellation arrives in a later piece.
    return false;
}

} // namespace ob
