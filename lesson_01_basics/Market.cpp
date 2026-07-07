#include "Market.h"
#include <algorithm>

Market::Market()
{
}

void Market::AddOrder(const Order& order)
{
	orders.push_back(order);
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
