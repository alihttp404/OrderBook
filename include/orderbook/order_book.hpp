#pragma once

#include "orderbook/types.hpp"

#include <functional>
#include <list>
#include <map>
#include <optional>
#include <vector>

namespace ob {

// ---------------------------------------------------------------------------
// OrderBook (Phase 1: correct, single-threaded, std::map based)
//
// Only the *shape* is defined in this piece — the data structures and the
// public interface. The matching logic is deliberately left as stubs; we'll
// fill it in one side at a time in the next pieces.
// ---------------------------------------------------------------------------
class OrderBook {
public:
    // A single price level: a FIFO queue of resting orders at one price.
    //
    // std::list (a doubly linked list) rather than std::vector/deque because:
    //   * We push new orders to the BACK (newest = worst time priority) and
    //     consume fills from the FRONT (oldest = best time priority) — a queue.
    //   * Cancellation removes an order from the MIDDLE of the queue. In a
    //     list that's O(1) given an iterator, and — crucially — every other
    //     order's iterator stays valid after the erase. That iterator
    //     stability is what will let us keep an id -> position index for O(1)
    //     cancel later, without invalidation bugs. A vector would invalidate
    //     iterators and shift elements on middle-erase.
    struct PriceLevel {
        std::list<Order> orders;  // front = oldest = highest time priority
    };

    OrderBook() = default;

    // Submit a limit or market order. Returns the trades it generated (empty
    // for now — matching is implemented in later pieces). Any unfilled
    // remainder of a limit order will rest in the book.
    std::vector<Trade> submit(const Order& order);

    // Cancel a resting order by id. Returns true if it was found and removed.
    // (Stub for now.)
    bool cancel(OrderId id);

    // --- Introspection, mainly for tests -----------------------------------

    // Best (highest) bid price, if any bids rest in the book.
    std::optional<Price> best_bid() const;

    // Best (lowest) ask price, if any asks rest in the book.
    std::optional<Price> best_ask() const;

    bool empty() const { return bids_.empty() && asks_.empty(); }

private:
    // THE COMPARATOR DIRECTION IS THE KEY DESIGN CHOICE HERE.
    //
    // We want begin() of each map to point at the *best* price for that side,
    // so the matching loop can always start from the front without extra work.
    //
    //   Bids: "best" = HIGHEST price a buyer will pay. std::greater makes the
    //         map iterate high -> low, so bids_.begin() is the top of book.
    //
    //   Asks: "best" = LOWEST price a seller will accept. std::less (the
    //         default) iterates low -> high, so asks_.begin() is the top of
    //         book.
    //
    // Same data structure, opposite ordering — that symmetry is the whole
    // trick. std::map keeps levels sorted so finding/creating a level and
    // walking in price order are both straightforward (O(log n) / in-order).
    std::map<Price, PriceLevel, std::greater<Price>> bids_;
    std::map<Price, PriceLevel, std::less<Price>>    asks_;
};

} // namespace ob
