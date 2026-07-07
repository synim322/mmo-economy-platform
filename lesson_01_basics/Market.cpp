#include "Market.h"
#include <algorithm>

Market::Market()
{
}

bool Market::AddOrder(const Order& order)
{
	if (!order.IsValid())
	{
		return false; // Invalid order, do not add
	}

	orders.push_back(order);
	return true; // Order added successfully
}

const std::vector<Order>& Market::GetAllOrders() const
{
	return orders;
}

Order* Market::FindOrderById(int orderId)
{
	auto it = std::find_if(orders.begin(), orders.end(), [orderId](const Order& o) {return o.GetOrderId() == orderId;});

	if (it != orders.end())
	{
		return &(*it);
	}
	else
	{
		return nullptr; // Order not found
	}
}

const Order* Market::FindOrderById(int orderId) const
{
	auto it = std::find_if(orders.begin(), orders.end(), [orderId](const Order& o) {return o.GetOrderId() == orderId;});

	if (it != orders.end())
	{
		return &(*it);
	}
	else
	{
		return nullptr; // Order not found
	}
}
