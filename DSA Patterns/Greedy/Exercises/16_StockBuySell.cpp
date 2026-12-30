/*
=============================================================================
        GREEDY PATTERN 16: STOCK BUY AND SELL
=============================================================================
INTUITION:
  prices[] is an array of stock prices. Maximize profit from buying and selling.

  SINGLE TRANSACTION (buy once, sell once):
    Track the minimum price seen so far.
    At each day: profit = price[i] - minSoFar. Update maxProfit.
    Think: "if I had to sell today, what's the best I could have bought for?"

  MULTIPLE TRANSACTIONS (buy/sell any number of times, no overlap):
    GREEDY KEY: capture every upward "slope."
    Profit = sum of all (price[i] - price[i-1]) where price[i] > price[i-1].
    Adding any negative daily gain would reduce profit -> skip it.

  WITH TRANSACTION FEE (pay fee on each sell):
    State machine greedy:
      hold = max profit while holding a stock
      cash = max profit while not holding
    At each price:
      cash = max(cash, hold + price - fee)  // sell today
      hold = max(hold, cash - price)         // buy today

  Single:   TC: O(n), SC: O(1)
  Multiple: TC: O(n), SC: O(1)
  With Fee: TC: O(n), SC: O(1)
*/

#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;

int stockSingleTxn(vector<int>& prices) {
    int minPrice = INF, maxProfit = 0;
    for (int p : prices) {
        maxProfit = max(maxProfit, p - minPrice);
        minPrice  = min(minPrice, p);
    }
    return maxProfit;
}

int stockMultipleTxn(vector<int>& prices) {
    int profit = 0;
    for (int i = 1; i < (int)prices.size(); i++)
        if (prices[i] > prices[i-1])
            profit += prices[i] - prices[i-1]; // capture every rising day
    return profit;
}

int stockWithFee(vector<int>& prices, int fee) {
    int hold = -prices[0]; // max profit while holding a stock
    int cash = 0;          // max profit while not holding
    for (int i = 1; i < (int)prices.size(); i++) {
        cash = max(cash, hold + prices[i] - fee); // sell today
        hold = max(hold, cash - prices[i]);        // buy today
    }
    return cash;
}

int main() {
    vector<int> prices  = {7, 1, 5, 3, 6, 4};
    cout << "Single txn max profit:   " << stockSingleTxn(prices)   << "\n"; // Expected: 5
    cout << "Multiple txn max profit: " << stockMultipleTxn(prices)  << "\n"; // Expected: 7

    vector<int> prices2 = {1, 3, 2, 8, 4, 9};
    cout << "With fee=2, max profit:  " << stockWithFee(prices2, 2) << "\n"; // Expected: 8

    return 0;
}
