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
};