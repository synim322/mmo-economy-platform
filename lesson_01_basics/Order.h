#pragma once
#include <string>

enum class OrderType
{
	BUY,
	SELL,
};

enum class ReduceQuantityStatus
{
	PartiallyFilled,
	FullyFilled,
	InvalidAmount,
	ExceedsAvailableQuantity
};

class Order
{
private:
	int orderId;
	int agentId;
	std::string resourceName;
	int quantity;
	int price;
	OrderType orderType;

	static constexpr int InvalidOrderId = -1;
	static constexpr int InvalidAgentId = -1;
	static constexpr const char* InvalidResourceName = "Unknown";
	static constexpr int InvalidQuantity = 0;
	static constexpr int InvalidPrice = 0;
public:
	Order(int orderId, int agentId,std::string resourceName, int quantity, int price, OrderType orderType);

	int GetOrderId() const;
	int GetAgentId() const;
	const std::string& GetResourceName() const;
	int GetQuantity() const;
	int GetPrice() const;
	OrderType GetOrderType() const;

	bool IsValid() const; // New method to check if the order is valid
	ReduceQuantityStatus ReduceQuantity(int amount);
};