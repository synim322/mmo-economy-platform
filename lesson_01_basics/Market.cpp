#include "Market.h"
#include <algorithm>

Market::Market()
{
}

AddOrderStatus Market::AddOrder(const Order& order)
{
	if (!order.IsValid())
	{
		return  AddOrderStatus::InvalidOrder; // Invalid order, do not add
	}

	if (FindOrderById(order.GetOrderId()) != nullptr)
	{
		return AddOrderStatus::DuplicateOrderId; // Duplicate order ID, do not add
	}

	orders.push_back(order);
	return AddOrderStatus::Success; // Order added successfully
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
