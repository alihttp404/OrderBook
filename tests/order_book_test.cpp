#include "orderbook/order_book.hpp"

#include <gtest/gtest.h>

using namespace ob;

// Piece-1 smoke test: this proves the toolchain, the library, and the
// GoogleTest wiring all work end to end. Real matching tests arrive with the
// buy-side piece.
TEST(OrderBookSkeleton, EmptyBookHasNoTopOfBook) {
    OrderBook book;

    EXPECT_TRUE(book.empty());
    EXPECT_FALSE(book.best_bid().has_value());  // no bids => nullopt
    EXPECT_FALSE(book.best_ask().has_value());  // no asks => nullopt
}
