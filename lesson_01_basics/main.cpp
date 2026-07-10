#include <iostream>
#include <string>
#include "Wallet.h"
#include "Agent.h"
#include "Transaction.h"
#include "Order.h"
#include "Market.h"
#include <vector>
#include "Trade.h"

/*
void PrintPlayerInfo(const Player& player)
{
	player.PrintInfo();
}

void PrintPlayerInfo2(Player hero)
{
	hero.PrintInfo();
}
*/

const char* StatusToString(TransactionStatus status)
{
	switch (status)
	{
	case TransactionStatus::Pending:
		return "Pending";
	case TransactionStatus::Completed:
		return "Completed";
	case TransactionStatus::InvalidParticipants:
		return "InvalidParticipants";
	case TransactionStatus::InsufficientFunds:
		return "InsufficientFunds";
	case TransactionStatus::InvalidAmount:
		return "InvalidAmount";
	default:
		return "Unknown";
	}
}

void PrintTransactionResult(const TransactionResult& result)
{
	std::cout << "Transaction ID: " << result.transactionId << "\n";
	std::cout << "Sender ID: " << result.senderId << "\n";
	std::cout << "Recipient ID: " << result.recipientId << "\n";
	std::cout << "Amount: " << result.amount << "\n";
	std::cout << "Status: " << StatusToString(result.status) << "\n";
	std::cout << "Status message: " << result.message << "\n";
	std::cout << "--------------------------\n";
}

const char* OrderTypeToString(OrderType orderType) 
{
	switch (orderType)
	{
	case OrderType::BUY:
		return "BUY";
	case OrderType::SELL:
		return "SELL";
	default:
		return "UNKNOWN";
	}
}

void PrintAllOrders(const std::vector<Order>& orders)
{
	for (const auto& order : orders)
	{
		std::cout << "Order ID: " << order.GetOrderId() << "\n";
		std::cout << "Agent ID: " << order.GetAgentId() << "\n";
		std::cout << "Resource Name: " << order.GetResourceName() << "\n";
		std::cout << "Quantity: " << order.GetQuantity() << "\n";
		std::cout << "Price: " << order.GetPrice() << "\n";
		std::cout << "Order Type: " << OrderTypeToString(order.GetOrderType()) << "\n";
		std::cout << "--------------------------\n";
	}
}

void PrintOrderInfo(const Order* order)
{
	if (order)
	{
		std::cout << "Order found:\n";
		std::cout << "Order ID: " << order->GetOrderId() << "\n";
		std::cout << "Quantity: " << order->GetQuantity() << "\n";
		std::cout << "--------------------------\n";
	}
	else
	{
		std::cout << "Order not found.\n";
		std::cout << "--------------------------\n";
	}
}

void PrintAddOrderResult(AddOrderStatus status)
{
	switch (status)
	{
	case AddOrderStatus::Success:
		std::cout << "Order added successfully.\n";
		std::cout << "--------------------------\n";
		break;
	case AddOrderStatus::InvalidOrder:
		std::cout << "Failed to add order: Invalid order.\n";
		std::cout << "--------------------------\n";
		break;
	case AddOrderStatus::DuplicateOrderId:
		std::cout << "Failed to add order: Duplicate order ID.\n";
		std::cout << "--------------------------\n";
		break;
	}
}

void PrintMarketSummary(const Market& market)
{
	std::cout << "Market Summary:\n";
	std::cout << "Total Orders: " << market.GetOrderCount() << "\n";
	std::cout << "Total BUY Orders: " << market.CountOrdersByType(OrderType::BUY) << "\n";
	std::cout << "Total SELL Orders: " << market.CountOrdersByType(OrderType::SELL) << "\n";
	std::cout << "Total Market Volume: " << market.GetTotalMarketVolume() << "\n";
	std::cout << "--------------------------\n";
}

void PrintBestBuyOrder(const Market& market)
{
	const Order* bestBuyOrder = market.FindBestBuyOrder();

	if (bestBuyOrder)
	{
		std::cout << "Best BUY Order:\n";
		std::cout << "Order ID: " << bestBuyOrder->GetOrderId() << "\n";
		std::cout << "Price: " << bestBuyOrder->GetPrice() << "\n";
	}
	else
	{
		std::cout << "No BUY orders available.\n";
	}

	std::cout << "--------------------------\n";
}

void PrintBestSellOrder(const Market& market)
{
	const Order* bestSellOrder = market.FindBestSellOrder();
	if (bestSellOrder)
	{
		std::cout << "Best SELL Order:\n";
		std::cout << "Order ID: " << bestSellOrder->GetOrderId() << "\n";
		std::cout << "Price: " << bestSellOrder->GetPrice() << "\n";
	}
	else
	{
		std::cout << "No SELL orders available.\n";
	}
	std::cout << "--------------------------\n";
}

void PrintBestBuyOrderByResource(const Market& market, const std::string& resourceName)
{
	const Order* bestBuyOrder = market.FindBestBuyOrderForResource(resourceName);
	if (bestBuyOrder)
	{
		std::cout << "Best BUY Order for resource '" << resourceName << "':\n";
		std::cout << "Order ID: " << bestBuyOrder->GetOrderId() << "\n";
		std::cout << "Price: " << bestBuyOrder->GetPrice() << "\n";
	}
	else
	{
		std::cout << "No BUY orders available for resource '" << resourceName << "'.\n";
	}
	std::cout << "--------------------------\n";
}

void PrintBestSellOrderByResource(const Market& market, const std::string& resourceName)
{
	const Order* bestSellOrder = market.FindBestSellOrderForResource(resourceName);
	if (bestSellOrder)
	{
		std::cout << "Best SELL Order for resource '" << resourceName << "':\n";
		std::cout << "Order ID: " << bestSellOrder->GetOrderId() << "\n";
		std::cout << "Price: " << bestSellOrder->GetPrice() << "\n";
	}
	else
	{
		std::cout << "No SELL orders available for resource '" << resourceName << "'.\n";
	}
	std::cout << "--------------------------\n";
}

void PrintOrderCountByResource(const Market& market, const std::string& resourceName)
{
	size_t count = market.CountOrdersByResource(resourceName);
	std::cout << "Total Orders for resource '" << resourceName << "': " << count << "\n";
	std::cout << "--------------------------\n";
}

void PrintCanMatchOrdersForResource(const Market& market, const std::string& resourceName)
{
	bool canMatch = market.CanMatchOrdersForResource(resourceName);
	if (canMatch)
	{
		std::cout << "There are matching BUY and SELL orders for resource '" << resourceName << "'.\n";
	}
	else
	{
		std::cout << "No matching BUY and SELL orders for resource '" << resourceName << "'.\n";
	}
	std::cout << "--------------------------\n";
}

void PrintMatchPreview(const MatchPreview& matchPreview)
{
	if (matchPreview.hasMatch)
	{
		std::cout << "Match Preview:\n";
		std::cout << "Buy Order ID: " << matchPreview.buyOrderId << "\n";
		std::cout << "Sell Order ID: " << matchPreview.sellOrderId << "\n";
		std::cout << "Resource Name: " << matchPreview.resourceName << "\n";
		std::cout << "Matched Quantity: " << matchPreview.matchedQuantity << "\n";
		std::cout << "Execution Price: " << matchPreview.executionPrice << "\n";
	}
	else
	{
		std::cout << "No matching orders found.\n";
	}
	std::cout << "--------------------------\n";
}

void PrintTradeInfo(const TradeCreationResult& result)
{
	if (result.status == TradeCreationStatus::Success && result.trade.has_value())
	{
		const Trade& trade = result.trade.value();
		std::cout << "Trade Created Successfully:\n";
		std::cout << "Trade ID: " << trade.GetTradeId() << "\n";
		std::cout << "Buy Order ID: " << trade.GetBuyOrderId() << "\n";
		std::cout << "Sell Order ID: " << trade.GetSellOrderId() << "\n";
		std::cout << "Resource Name: " << trade.GetResourceName() << "\n";
		std::cout << "Quantity: " << trade.GetQuantity() << "\n";
		std::cout << "Price: " << trade.GetPrice() << "\n";
		std::cout << "Total Value: " << trade.GetTotalValue() << "\n";
	}
	else
	{
		std::cout << "Failed to create trade. Status: ";
		switch (result.status)
		{
		case TradeCreationStatus::NoMatch:
			std::cout << "NoMatch\n";
			break;
		case TradeCreationStatus::InvalidTradeId:
			std::cout << "InvalidTradeId\n";
			break;
		case TradeCreationStatus::InvalidPreviewData:
			std::cout << "InvalidPreviewData\n";
			break;
		default:
			std::cout << "Unknown\n";
			break;
		}
	}

	std::cout << "--------------------------\n";
}

void PrintReduceQuantityStatus(ReduceQuantityStatus status)
{
	switch (status)
	{
	case ReduceQuantityStatus::PartiallyFilled:
		std::cout << "Order partially filled.\n";
		break;
	case ReduceQuantityStatus::FullyFilled:
		std::cout << "Order fully filled.\n";
		break;
	case ReduceQuantityStatus::InvalidAmount:
		std::cout << "Invalid amount to reduce.\n";
		break;
	case ReduceQuantityStatus::ExceedsAvailableQuantity:
		std::cout << "Amount exceeds available quantity.\n";
		break;
	default:
		std::cout << "Unknown status.\n";
		break;
	}
	std::cout << "--------------------------\n";
}

int main()
{
	Agent agent1(123, "Agent1", 100);
	Agent agent2(456, "Agent2", 50);

	agent1.PrintInfo();
	agent2.PrintInfo();

	Order order1(1, agent1.GetId(), "Wood", 15, 200, OrderType::BUY);
	Order order2(2, agent1.GetId(), "Wood", 10, 180, OrderType::SELL);
	Order order3(3, agent1.GetId(), "Stone", 20, 37, OrderType::BUY);
	Order order4(4, agent1.GetId(), "Stone", 15, 60, OrderType::SELL);
	Order order5(4, agent1.GetId(), "Resource4", 5, 75, OrderType::BUY); // Duplicate order ID
	Order order6(5, agent2.GetId(), "Iron", 10, 15, OrderType::SELL);
	Order order7(6, agent2.GetId(), "Gold", 20, 150, OrderType::BUY);
	Order order8(7, agent2.GetId(), "", 15, 150, OrderType::SELL); // invalid resource name

	Market market;

	PrintAddOrderResult(market.AddOrder(order1));
	PrintAddOrderResult(market.AddOrder(order2));
	PrintAddOrderResult(market.AddOrder(order3));
	PrintAddOrderResult(market.AddOrder(order4));
	PrintAddOrderResult(market.AddOrder(order5)); // Attempt to add duplicate order ID
	PrintAddOrderResult(market.AddOrder(order6)); 
	PrintAddOrderResult(market.AddOrder(order7));
	PrintAddOrderResult(market.AddOrder(order8)); // Attempt to add invalid order

	PrintAllOrders(market.GetAllOrders());

	Order* foundOrder = market.FindOrderById(1);

	PrintOrderInfo(foundOrder);

	const Market& constMarket = market;

	const Order* constFoundOrder = constMarket.FindOrderById(4);

	PrintOrderInfo(constFoundOrder);
	
	const Order* constNotFoundOrder = constMarket.FindOrderById(999);

	PrintOrderInfo(constNotFoundOrder);

	PrintMarketSummary(market);

	PrintBestBuyOrder(market);
	PrintBestSellOrder(market);

	PrintOrderCountByResource(market, "Gold");
	PrintBestBuyOrderByResource(market, "Gold");
	PrintBestSellOrderByResource(market, "Gold");

	PrintOrderCountByResource(market, "Wood");
	PrintBestBuyOrderByResource(market, "Wood");
	PrintBestSellOrderByResource(market, "Wood");

	PrintOrderCountByResource(market, "Stone");
	PrintBestBuyOrderByResource(market, "Stone");
	PrintBestSellOrderByResource(market, "Stone");

	PrintCanMatchOrdersForResource(market, "Gold");
	PrintCanMatchOrdersForResource(market, "Wood");
	PrintCanMatchOrdersForResource(market, "Stone");
	PrintCanMatchOrdersForResource(market, ""); // Invalid resource name

	PrintMatchPreview(market.CreateMatchPreviewForResource("Wood"));
	PrintMatchPreview(market.CreateMatchPreviewForResource("Stone"));
	PrintMatchPreview(market.CreateMatchPreviewForResource("Iron"));

	PrintTradeInfo(market.CreateTradeFromPreview(1, market.CreateMatchPreviewForResource("Wood")));
	PrintTradeInfo(market.CreateTradeFromPreview(2, market.CreateMatchPreviewForResource("Stone")));
	PrintTradeInfo(market.CreateTradeFromPreview(0, market.CreateMatchPreviewForResource("Wood")));

	MatchPreview invalidPreview{ true, 10, 11, "Water", 0, 10.0 };

	PrintTradeInfo(market.CreateTradeFromPreview(3, invalidPreview));

	Order orderToReduce1(8, agent1.GetId(), "Wood", 10, 200, OrderType::BUY);
	Order orderToReduce2(9, agent1.GetId(), "Stone", 10, 200, OrderType::SELL);
	Order orderToReduce3(10, agent1.GetId(), "Iron", 10, 200, OrderType::BUY);
	Order orderToReduce4(11, agent1.GetId(), "Gold", 10, 200, OrderType::SELL);
	
	PrintReduceQuantityStatus(orderToReduce1.ReduceQuantity(4)); // Reduce by 4, should be partially filled
	PrintOrderInfo(&orderToReduce1);
	PrintReduceQuantityStatus(orderToReduce2.ReduceQuantity(10));
	PrintOrderInfo(&orderToReduce2);
	PrintReduceQuantityStatus(orderToReduce3.ReduceQuantity(15));
	PrintOrderInfo(&orderToReduce3);
	PrintReduceQuantityStatus(orderToReduce4.ReduceQuantity(0));
	PrintOrderInfo(&orderToReduce4);

	return 0;
}