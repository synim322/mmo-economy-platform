#include "Order.h"

Order::Order(int newOrderId, int newAgentId, std::string newResourceName, int newQuantity, int newPrice, OrderType newOrderType)
	: orderId(newOrderId), agentId(newAgentId), resourceName(newResourceName), quantity(newQuantity), price(newPrice), orderType(newOrderType)
{
	if (orderId < 0)
	{
		orderId = InvalidOrderId; // Invalid order ID
	}

	if (agentId < 0)
	{
		agentId = InvalidAgentId; // Invalid agent ID
	}

	if (resourceName.empty())
	{
		resourceName = InvalidResourceName; // Default resource name
	}

	if (quantity <= 0)
	{
		quantity = InvalidQuantity; // Invalid quantity
	}

	if (price <= 0)
	{
		price = InvalidPrice; // Invalid price
	}
}

int Order::GetOrderId() const
{
	return orderId;
}

int Order::GetAgentId() const
{
	return agentId;
}	

const std::string& Order::GetResourceName() const
{
	return resourceName;
}

int Order::GetQuantity() const
{
	return quantity;
}

int Order::GetPrice() const
{
	return price;
}

OrderType Order::GetOrderType() const
{
	return orderType;
}

