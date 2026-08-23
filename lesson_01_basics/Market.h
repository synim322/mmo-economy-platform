#pragma once
#include <vector>
#include "Order.h"
#include <string>
#include "Trade.h"

enum class AddOrderStatus
{
	Success,
	InvalidOrder,
	DuplicateOrderId
};

enum class TradeApplicationStatus
{
	Success,
	InvalidTrade,
	BuyOrderNotFound,
	SellOrderNotFound,
	OrderTypeMismatch,
	ResourceMismatch,
	InsufficientOrderQuantity,
	QuantityReductionFailed,
	SelfTradeNotAllowed
};

struct MatchPreview
{
	bool hasMatch;
	int buyOrderId;
	int sellOrderId;
	std::string resourceName;
	int matchedQuantity;
	double executionPrice; // New member variable to store the execution price
};

class Market
{
private:
	std::vector<Order> orders; // Vector to store orders
public:
	Market();

	AddOrderStatus AddOrder(const Order& order);
	const std::vector<Order>& GetAllOrders() const;

	Order* FindOrderById(int orderId);
	const Order* FindOrderById(int orderId) const;
	size_t GetOrderCount() const; // New method to get the number of orders
	size_t CountOrdersByType(OrderType orderType) const; // New method to count orders by type
	double GetTotalMarketVolume() const; // New method to calculate total market volume
	const Order* FindBestBuyOrder() const;
	const Order* FindBestSellOrder() const;
	size_t CountOrdersByResource(const std::string& resourceName) const; // New method to count orders by resource name
	const Order* FindBestBuyOrderForResource(const std::string& resourceName) const; // New method to find the best BUY order by resource name
	const Order* FindBestSellOrderForResource(const std::string& resourceName) const; // New method to find the best SELL order by resource name
	bool CanMatchOrdersForResource(const std::string& resourceName) const; // New method to check if there are matching BUY and SELL orders for a resource
	MatchPreview CreateMatchPreviewForResource(const std::string& resourceName) const; // New method to create a match preview for a resource
	TradeCreationResult CreateTradeFromPreview(int setTradeId,const MatchPreview& matchPreview) const; // New method to create a trade from a match preview
	TradeApplicationStatus ApplyTradeToOrders(const Trade& trade);
};