#include "Order.h"

Order::Order(int newOrderId, int newAgentId, std::string newResourceName, int newQuantity, int newPrice, OrderType newOrderType)
	: orderId(newOrderId), agentId(newAgentId), resourceName(newResourceName), quantity(newQuantity), price(newPrice), orderType(newOrderType)
{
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

bool Order::IsValid() const
{
	if (orderId <= InvalidOrderId)
	{ // Invalid order ID
		return false; // Invalid order
	}

	if (agentId <= InvalidAgentId)
	{
		return false; // Invalid order
	}

	if (resourceName.empty())
	{
		return false; // Invalid order
	}

	if (resourceName == InvalidResourceName)
	{
		return false; // Invalid order
	}

	if (quantity <= InvalidQuantity)
	{
		return false; // Invalid order
	}

	if (price <= InvalidPrice)
	{
		return false; // Invalid order
	}

	return true;
}

ReduceQuantityStatus Order::ReduceQuantity(int amount)
{
	if (amount <= 0)
	{
		return ReduceQuantityStatus::InvalidAmount; // Invalid amount, do nothing
	}

	if (amount > quantity)
	{
		return ReduceQuantityStatus::ExceedsAvailableQuantity; // Exceeds available quantity, do nothing
	}

	quantity -= amount; // Reduce the quantity

	if (quantity == 0)
	{
		return ReduceQuantityStatus::FullyFilled; // Order is fully filled
	}

	return ReduceQuantityStatus::PartiallyFilled; // Order is partially filled
}

