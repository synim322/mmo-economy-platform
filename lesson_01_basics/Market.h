#pragma once
#include <vector>
#include "Order.h"

enum class AddOrderStatus
{
	Success,
	InvalidOrder,
	DuplicateOrderId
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
};