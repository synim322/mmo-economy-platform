#include "Market.h"
#include <algorithm>
#include <numeric>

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

size_t Market::GetOrderCount() const
{
	return orders.size();
}

size_t Market::CountOrdersByType(OrderType orderType) const
{
	return std::count_if(orders.begin(), orders.end(), [orderType](const Order& o) {return o.GetOrderType() == orderType;});
}

double Market::GetTotalMarketVolume() const
{
	return std::accumulate(orders.begin(), orders.end(), 0.0, [](double total, const Order& o) {return total + (o.GetQuantity() * o.GetPrice());});
}

const Order* Market::FindBestBuyOrder() const
{
	auto it = std::find_if(orders.begin(), orders.end(), [](const Order& o) {return o.GetOrderType() == OrderType::BUY;});

	if (it == orders.end())
	{
		return nullptr; // No BUY orders found
	}

	auto best = it;

	for (; it != orders.end(); ++it)
	{
		if (it->GetOrderType() == OrderType::BUY && it->GetPrice() > best->GetPrice())
		{
			best = it;
		}
	} 

	if (best->GetOrderType() == OrderType::BUY)
	{
		return &(*best);
	}
	else
	{
		return nullptr; // No BUY orders found
	}
}

const Order* Market::FindBestSellOrder() const
{
	auto it = std::find_if(orders.begin(), orders.end(), [](const Order& o) {return o.GetOrderType() == OrderType::SELL;});

	if (it == orders.end())
	{
		return nullptr; // No SELL orders found
	}

	auto best = it;

	for (; it != orders.end(); ++it)
	{
		if (it->GetOrderType() == OrderType::SELL && it->GetPrice() < best->GetPrice())
		{
			best = it;
		}
	}

	if (best->GetOrderType() == OrderType::SELL)
	{
		return &(*best);
	}
	else
	{
		return nullptr; // No SELL orders found
	}
}

size_t Market::CountOrdersByResource(const std::string& resourceName) const
{
	if (resourceName.empty())
	{
		return 0; // Invalid resource name, return 0
	}

	return std::count_if(orders.begin(), orders.end(), [&resourceName](const Order& o) {return o.GetResourceName() == resourceName;});
}

const Order* Market::FindBestBuyOrderForResource(const std::string& resourceName) const
{
	if (resourceName.empty())
	{
		return nullptr; // Invalid resource name, return nullptr
	}

	auto it = std::find_if(orders.begin(), orders.end(), [&resourceName](const Order& o) {return o.GetOrderType() == OrderType::BUY && o.GetResourceName() == resourceName;});

	if (it == orders.end())
	{
		return nullptr; // No BUY orders found for the given resource
	}

	auto best = it;

	for (; it != orders.end(); ++it)
	{
		if (it->GetOrderType() == OrderType::BUY && it->GetResourceName() == resourceName && it->GetPrice() > best->GetPrice())
		{
			best = it;
		}
	}

	return &(*best);
}

const Order* Market::FindBestSellOrderForResource(const std::string& resourceName) const
{
	if (resourceName.empty())
	{
		return nullptr; // Invalid resource name, return nullptr
	}

	auto it = std::find_if(orders.begin(), orders.end(), [&resourceName](const Order& o) {return o.GetOrderType() == OrderType::SELL && o.GetResourceName() == resourceName;});

	if (it == orders.end())
	{
		return nullptr; // No SELL orders found for the given resource
	}

	auto best = it;

	for (; it != orders.end(); ++it)
	{
		if (it->GetOrderType() == OrderType::SELL && it->GetResourceName() == resourceName && it->GetPrice() < best->GetPrice())
		{
			best = it;
		}
	}

	return &(*best);
}

bool Market::CanMatchOrdersForResource(const std::string& resourceName) const
{
	if (resourceName.empty())
	{
		return false; // Invalid resource name, return false
	}

	auto bestBuyOrder = FindBestBuyOrderForResource(resourceName);
	auto bestSellOrder = FindBestSellOrderForResource(resourceName);

	if (!bestBuyOrder)
	{
		return false; // No BUY orders for the resource
	}

	if (!bestSellOrder)
	{
		return false; // No SELL orders for the resource
	}
	
	if (bestBuyOrder->GetPrice() >= bestSellOrder->GetPrice())
	{
		return true; // There are matching BUY and SELL orders for the resource
	}
	else
	{
		return false;
	}
}

MatchPreview Market::CreateMatchPreviewForResource(const std::string& resourceName) const
{
	auto bestBuyOrder = FindBestBuyOrderForResource(resourceName);
	auto bestSellOrder = FindBestSellOrderForResource(resourceName);

	if (!bestBuyOrder || !bestSellOrder)
	{
		return { false, -1, -1, resourceName, 0, 0 }; // No match possible
	}

	if (bestBuyOrder->GetPrice() < bestSellOrder->GetPrice())
	{
		return { false, -1, -1, resourceName, 0, 0 }; // No match possible
	}
	else
	{
		return { true, bestBuyOrder->GetOrderId(), bestSellOrder->GetOrderId(), resourceName, std::min(bestBuyOrder->GetQuantity(), bestSellOrder->GetQuantity()), static_cast<double>(bestSellOrder->GetPrice()) };
	}
}

TradeCreationResult Market::CreateTradeFromPreview(int setTradeId, const MatchPreview& matchPreview) const
{
	if (setTradeId <= 0)
	{
		return { TradeCreationStatus::InvalidTradeId, std::nullopt }; // Invalid trade ID
	}

	if (!matchPreview.hasMatch)
	{
		return { TradeCreationStatus::NoMatch, std::nullopt }; // No match available
	}

	Trade trade(setTradeId, matchPreview.buyOrderId, matchPreview.sellOrderId, matchPreview.resourceName, matchPreview.matchedQuantity, matchPreview.executionPrice);

	if (!trade.IsValid())
	{
		return { TradeCreationStatus::InvalidPreviewData, std::nullopt }; // Invalid trade data
	}
	else
	{
		return { TradeCreationStatus::Success, trade }; // Trade created successfully
	}
}

TradeApplicationStatus Market::ApplyTradeToOrders(const Trade& trade)
{
	if (!trade.IsValid())
	{
		return TradeApplicationStatus::InvalidTrade;
	}

	auto sellOrder = Market::FindOrderById(trade.GetSellOrderId());

	if (sellOrder == nullptr)
	{
		return TradeApplicationStatus::SellOrderNotFound;
	}

	auto buyOrder = Market::FindOrderById(trade.GetBuyOrderId());

	if (buyOrder == nullptr)
	{
		return TradeApplicationStatus::BuyOrderNotFound;
	}

	if (sellOrder->GetOrderType() != OrderType::SELL || buyOrder->GetOrderType() != OrderType::BUY)
	{
		return TradeApplicationStatus::OrderTypeMismatch;
	}

	if (sellOrder->GetAgentId() == buyOrder->GetAgentId())
	{
		return TradeApplicationStatus::SelfTradeNotAllowed;
	}

	if (sellOrder->GetResourceName() != trade.GetResourceName())
	{
		return TradeApplicationStatus::ResourceMismatch;
	}

	if (buyOrder->GetResourceName() != trade.GetResourceName())
	{
		return TradeApplicationStatus::ResourceMismatch;
	}

	if (sellOrder->GetQuantity() < trade.GetQuantity())
	{
		return TradeApplicationStatus::InsufficientOrderQuantity;
	}

	if (buyOrder->GetQuantity() < trade.GetQuantity())
	{
		return TradeApplicationStatus::InsufficientOrderQuantity;
	}

	auto reduceSell = sellOrder->ReduceQuantity(trade.GetQuantity());

	if (reduceSell == ReduceQuantityStatus::InvalidAmount)
	{
		return TradeApplicationStatus::QuantityReductionFailed;
	}

	if (reduceSell == ReduceQuantityStatus::ExceedsAvailableQuantity)
	{
		return TradeApplicationStatus::QuantityReductionFailed;
	}

	auto reduceBuy = buyOrder->ReduceQuantity(trade.GetQuantity());

	if (reduceBuy == ReduceQuantityStatus::InvalidAmount)
	{
		return TradeApplicationStatus::QuantityReductionFailed;
	}

	if (reduceBuy == ReduceQuantityStatus::ExceedsAvailableQuantity)
	{
		return TradeApplicationStatus::QuantityReductionFailed;
	}

	return TradeApplicationStatus::Success;
}

