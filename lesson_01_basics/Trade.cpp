#include "Trade.h"

Trade::Trade(int baseTradeId, int baseBuyOrderId, int baseSellOrderId, std::string baseResourceName, int baseQuantity, double basePrice)
	: tradeId(baseTradeId), buyOrderId(baseBuyOrderId), sellOrderId(baseSellOrderId), resourceName(baseResourceName), quantity(baseQuantity), price(basePrice)
{
	totalValue = basePrice * baseQuantity; // Calculate total value
}

int Trade::GetTradeId() const
{
	return tradeId;
}

int Trade::GetBuyOrderId() const
{
	return buyOrderId;
}

int Trade::GetSellOrderId() const
{
	return sellOrderId;
}

const std::string& Trade::GetResourceName() const
{
	return resourceName;
}

int Trade::GetQuantity() const
{
	return quantity;
}

double Trade::GetPrice() const
{
	return price;
}

double Trade::GetTotalValue() const
{
	return totalValue;
}

bool Trade::IsValid() const
{
	if (tradeId <= 0)
	{
		return false; // Invalid trade ID
	}
	if (buyOrderId <= 0)
	{
		return false; // Invalid buy order ID
	}
	if (sellOrderId <= 0)
	{
		return false; // Invalid sell order ID
	}
	if (buyOrderId == sellOrderId)
	{
		return false;
	}
	if (resourceName.empty())
	{
		return false; // Invalid resource name
	}
	if (resourceName == "Unknown")
	{
		return false; // Invalid resource name
	}
	if (quantity <= 0)
	{
		return false; // Invalid quantity
	}
	if (price <= 0.0)
	{
		return false; // Invalid price
	}
	if (totalValue <= 0.0)
	{
		return false; // Invalid total value
	}
	return true; // Trade is valid
}

