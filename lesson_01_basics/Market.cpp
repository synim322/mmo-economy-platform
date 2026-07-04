#include "Market.h"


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