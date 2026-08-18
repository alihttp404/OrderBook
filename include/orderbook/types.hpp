#pragma once

#include <cstdint>

namespace ob {

// ---------------------------------------------------------------------------
// Strong type aliases.
//
// We give the primitive quantities names so the intent is visible at call
// sites and so we can widen/narrow them in one place later. Fixed-width
// integers (<cstdint>) instead of `int`/`long` because the on-the-wire and
// in-memory size of these fields must be deterministic across platforms — a
// matching engine that behaves differently on two machines is worthless.
// ---------------------------------------------------------------------------

// Unique identifier for an order. 64 bits: even at millions of orders/sec you
// won't wrap a uint64 in any realistic runtime.
using OrderId = std::uint64_t;

// PRICE IS AN INTEGER. This is the single most important type decision here.
//
// Prices are expressed in the smallest tradable increment ("ticks", or cents).
// A price of 101.25 with a $0.01 tick is stored as the integer 10125.
//
// Why never a float/double:
//   * Floating point cannot represent most decimal fractions exactly
//     (0.1 + 0.2 != 0.3). In an order book we compare prices for *equality*
//     to decide whether two orders sit at the same level and *ordering* to
//     decide who is best. Both break subtly with float rounding.
//   * Money must be exact. A one-ULP error is a real financial discrepancy.
//   * Integer comparison is also exact and fast — a bonus, not the reason.
//
// Signed (int64) rather than unsigned so we can represent spreads/deltas and
// sentinel/invalid prices without underflow surprises.
using Price = std::int64_t;

// Order size, in whole units (shares/lots/contracts). Unsigned: a negative
// quantity is never meaningful, and we want the full positive range.
using Quantity = std::uint64_t;

// A monotonically increasing sequence stamp used for time priority. See the
// note on Order::timestamp below for why FIFO ordering does NOT actually
// depend on reading this value.
using Timestamp = std::uint64_t;

// Which side of the book an order sits on.
enum class Side : std::uint8_t {
    Buy,   // a bid — willing to buy at or below its price
    Sell,  // an ask/offer — willing to sell at or above its price
};

// Order semantics.
enum class OrderType : std::uint8_t {
    // Rest in the book at a specified price if it can't fully trade now.
    // Only crosses against prices at least as good as its limit.
    Limit,

    // Trade immediately against the best available prices, ignoring its own
    // price field, until filled or the opposing side is exhausted. Any
    // remainder is discarded (it never rests). We'll implement this behaviour
    // in a later piece.
    Market,
};

// ---------------------------------------------------------------------------
// Order
//
// A plain aggregate. In Phase 1 we favour clarity over packing/alignment
// tricks — the performance rewrite comes later.
// ---------------------------------------------------------------------------
struct Order {
    OrderId   id{};
    Side      side{};
    OrderType type{};

    // For a Limit order: the worst price the owner will accept.
    // For a Market order: ignored (there is no limit).
    Price     price{};

    // Remaining open quantity. As the order is (partially) filled this
    // decrements; it hits 0 when the order is fully filled. We store the
    // *remaining* size rather than original+filled because the book only ever
    // needs "how much is still live" — keeping one number removes a class of
    // "did I update both fields?" bugs. Original size can be reconstructed by
    // the caller if it cares.
    Quantity  quantity{};

    // Time-priority stamp, assigned by the caller (or engine) in submission
    // order. IMPORTANT: FIFO time priority within a price level is enforced
    // *structurally* by the order in which we append to that level's queue —
    // we never sort by this field. It exists for auditing/trade records and as
    // a tie-break concept you can point to in interviews, not as the mechanism.
    Timestamp timestamp{};
};

// ---------------------------------------------------------------------------
// Trade
//
// The record produced when an incoming ("taker") order matches a resting
// ("maker") order. One match = one Trade. A single incoming order can produce
// many Trades as it sweeps multiple resting orders / levels.
// ---------------------------------------------------------------------------
struct Trade {
    OrderId  maker_order_id{};  // the resting order that was hit
    OrderId  taker_order_id{};  // the incoming order that crossed

    // The execution price is the MAKER's (resting order's) price, always.
    // The resting order set the terms of the market; if the taker was willing
    // to pay more, the difference ("price improvement") accrues to the taker.
    // This is a standard exchange rule and a classic interview question.
    Price    price{};

    Quantity quantity{};   // amount traded in this match
    Timestamp timestamp{}; // when the match occurred
};

} // namespace ob
