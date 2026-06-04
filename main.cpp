#include <iostream>
#include <vector>
#include <algorithm>
#include <concepts>
#include <ranges>

using namespace std;

template < floating_point T>
vector<T> calculateOptionPayoff(const vector<T>& stockPrices, T strikePrice, bool isCall) {
	vector<T> payoffs;

	payoffs.reserve(stockPrices.size());

	for (const T spot : stockPrices) {

		const T payoff = isCall ? max(spot - strikePrice, T(0)) : max(strikePrice - spot, T(0));
		
		payoffs.push_back(payoff);
	}
	return payoffs;
}

int main() {
	const vector<double> stockPrices = { 90.0, 100.0, 110.0 , 120.0};
	constexpr double strikePrice = 100.0;

	const auto callPayoffs = calculateOptionPayoff(stockPrices, strikePrice, true);
	const auto putPayoffs = calculateOptionPayoff(stockPrices, strikePrice, false);

	cout << "Call Option Payoffs:" << endl;
	for (const auto c : callPayoffs) {
		cout << c << endl;
	}
	cout << "\nPut Option Payoffs:" << endl;
	for (const auto p : putPayoffs) {
		cout << p << endl;
	}
	return 0;
}