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

void PrintTradeApplicationStatus(TradeApplicationStatus status)
{
	switch (status)
	{
	case TradeApplicationStatus::InvalidTrade:
		std::cout << "Invalid trade \n";
		break;
	case TradeApplicationStatus::BuyOrderNotFound:
		std::cout << "Buy order not found \n";
		break;
	case TradeApplicationStatus::SellOrderNotFound:
		std::cout << "Sell order not found \n";
		break;
	case TradeApplicationStatus::OrderTypeMismatch:
		std::cout << "Order Type not match \n";
		break;
	case TradeApplicationStatus::ResourceMismatch:
		std::cout << "Resource Mismatch \n";
		break;
	case TradeApplicationStatus::InsufficientOrderQuantity:
		std::cout << "Insufficient Order Quantity \n";
		break;
	case TradeApplicationStatus::QuantityReductionFailed:
		std::cout << "Quantity Reduction Failed \n";
		break;
	case TradeApplicationStatus::SelfTradeNotAllowed:
		std::cout << "Self trade not allowed \n";
		break;
	case TradeApplicationStatus::Success:
		std::cout << "Success \n";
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
	Order order3(3, agent1.GetId(), "Stone", 10, 30, OrderType::BUY);
	Order order4(4, agent2.GetId(), "Stone", 8, 30, OrderType::SELL);
	Order order5(5, agent1.GetId(), "Iron", 15, 75, OrderType::BUY);
	Order order6(6, agent2.GetId(), "Iron", 5, 15, OrderType::SELL);
	Order order7(7, agent2.GetId(), "Gold", 20, 150, OrderType::BUY);
	Order order8(8, agent2.GetId(), "Gold", 7, 150, OrderType::BUY);
	Order order9(9, agent1.GetId(), "Stone", 5, 150, OrderType::BUY);
	Order order10(10, agent1.GetId(), "Tank", 10, 150, OrderType::BUY);
	Order order11(11, agent2.GetId(), "Tank", 15, 150, OrderType::SELL);

	{
		Market market1;

		market1.AddOrder(order1);
		market1.AddOrder(order2);

		auto matchPTest_1 = market1.CreateTradeFromPreview(1, market1.CreateMatchPreviewForResource("Wood"));

		PrintOrderInfo(market1.FindOrderById(order1.GetOrderId()));
		PrintOrderInfo(market1.FindOrderById(order2.GetOrderId()));

		if (matchPTest_1.trade.has_value() && matchPTest_1.status == TradeCreationStatus::Success)
		{
			PrintTradeApplicationStatus(market1.ApplyTradeToOrders(matchPTest_1.trade.value()));
		}

		PrintOrderInfo(market1.FindOrderById(order1.GetOrderId()));
		PrintOrderInfo(market1.FindOrderById(order2.GetOrderId()));
	}

	std::cout << "--------------------------\n";

	{
		Market market2;

		market2.AddOrder(order3);
		market2.AddOrder(order4);

		PrintOrderInfo(market2.FindOrderById(order3.GetOrderId()));
		PrintOrderInfo(market2.FindOrderById(order4.GetOrderId()));

		Trade matchPTest_2(2, 3, 4, "Stone", 5, 30.0);

		PrintTradeApplicationStatus(market2.ApplyTradeToOrders(matchPTest_2));

		PrintOrderInfo(market2.FindOrderById(order3.GetOrderId()));
		PrintOrderInfo(market2.FindOrderById(order4.GetOrderId()));

	}

	{
		Market market3;

		market3.AddOrder(order5);
		market3.AddOrder(order6);

		PrintOrderInfo(market3.FindOrderById(order5.GetOrderId()));
		PrintOrderInfo(market3.FindOrderById(order6.GetOrderId()));

		Trade matchPTest_3(3, 5, 6, "Iron", 5, 10.0);

		PrintTradeApplicationStatus(market3.ApplyTradeToOrders(matchPTest_3));

		PrintOrderInfo(market3.FindOrderById(order5.GetOrderId()));
		PrintOrderInfo(market3.FindOrderById(order6.GetOrderId()));
	}

	std::cout << "--------------------------\n";

	{
		Market market4;

		market4.AddOrder(order7);
		market4.AddOrder(order8);

		Trade matchPTest_4(4, 7, 8, "Gold", 5, 10.0);

		PrintOrderInfo(market4.FindOrderById(order7.GetOrderId()));
		PrintOrderInfo(market4.FindOrderById(order8.GetOrderId()));

		PrintTradeApplicationStatus(market4.ApplyTradeToOrders(matchPTest_4));

		PrintOrderInfo(market4.FindOrderById(order7.GetOrderId()));
		PrintOrderInfo(market4.FindOrderById(order8.GetOrderId()));
	}

	std::cout << "--------------------------\n";

	{
		Market market5;

		market5.AddOrder(order1);
		market5.AddOrder(order2);

		Trade matchPTest_5(5, 1, 2, "", 5, 10.0);

		PrintOrderInfo(market5.FindOrderById(order1.GetOrderId()));
		PrintOrderInfo(market5.FindOrderById(order2.GetOrderId()));

		PrintTradeApplicationStatus(market5.ApplyTradeToOrders(matchPTest_5));

		PrintOrderInfo(market5.FindOrderById(order1.GetOrderId()));
		PrintOrderInfo(market5.FindOrderById(order2.GetOrderId()));
	}

	std::cout << "--------------------------\n";

	{
		Market market6;

		market6.AddOrder(order3);

		Trade matchPTest_6(6, 3, 4, "Stone", 5, 10.0);

		PrintOrderInfo(market6.FindOrderById(order3.GetOrderId()));

		PrintTradeApplicationStatus(market6.ApplyTradeToOrders(matchPTest_6));

		PrintOrderInfo(market6.FindOrderById(order3.GetOrderId()));
	}

	std::cout << "--------------------------\n";

	{
		Market market7;

		market7.AddOrder(order4);

		Trade matchPTest_7(7, 3, 4, "Stone", 5, 10.0);

		PrintOrderInfo(market7.FindOrderById(order4.GetOrderId()));

		PrintTradeApplicationStatus(market7.ApplyTradeToOrders(matchPTest_7));

		PrintOrderInfo(market7.FindOrderById(order4.GetOrderId()));
	}

	std::cout << "--------------------------\n";

	{
		Market market8;

		market8.AddOrder(order5);
		market8.AddOrder(order6);

		Trade matchPTest(8, 5, 6, "Iron", 1000, 10.0);

		PrintOrderInfo(market8.FindOrderById(order5.GetOrderId()));
		PrintOrderInfo(market8.FindOrderById(order6.GetOrderId()));

		PrintTradeApplicationStatus(market8.ApplyTradeToOrders(matchPTest));

		PrintOrderInfo(market8.FindOrderById(order5.GetOrderId()));
		PrintOrderInfo(market8.FindOrderById(order6.GetOrderId()));
	}

	std::cout << "--------------------------\n";

	{
		Market market9;

		market9.AddOrder(order5);
		market9.AddOrder(order6);

		Trade matchPTest_9(9, 5, 6, "Iron", 11, 10.0);

		PrintOrderInfo(market9.FindOrderById(order5.GetOrderId()));
		PrintOrderInfo(market9.FindOrderById(order6.GetOrderId()));

		PrintTradeApplicationStatus(market9.ApplyTradeToOrders(matchPTest_9));

		PrintOrderInfo(market9.FindOrderById(order5.GetOrderId()));
		PrintOrderInfo(market9.FindOrderById(order6.GetOrderId()));
	}

	std::cout << "--------------------------\n";

	{
		Market market10;

		market10.AddOrder(order9);
		market10.AddOrder(order4);

		Trade matchPTest_10(10, 9, 4, "Stone", 6, 10.0);

		PrintOrderInfo(market10.FindOrderById(order9.GetOrderId()));
		PrintOrderInfo(market10.FindOrderById(order4.GetOrderId()));

		PrintTradeApplicationStatus(market10.ApplyTradeToOrders(matchPTest_10));

		PrintOrderInfo(market10.FindOrderById(order9.GetOrderId()));
		PrintOrderInfo(market10.FindOrderById(order4.GetOrderId()));
	}

	std::cout << "--------------------------\n";

	{
		Market market11;

		market11.AddOrder(order10);
		market11.AddOrder(order11);

		Trade matchPTest_11(11, 10, 11, "AK-47", 5, 10.0);

		PrintOrderInfo(market11.FindOrderById(order10.GetOrderId()));
		PrintOrderInfo(market11.FindOrderById(order11.GetOrderId()));

		PrintTradeApplicationStatus(market11.ApplyTradeToOrders(matchPTest_11));

		PrintOrderInfo(market11.FindOrderById(order10.GetOrderId()));
		PrintOrderInfo(market11.FindOrderById(order11.GetOrderId()));
	}

	/*
	Market market

	
	market.AddOrder(order1);
	market.AddOrder(order2);
	market.AddOrder(order3);
	market.AddOrder(order4);
	market.AddOrder(order5); // Attempt to add duplicate order ID
	market.AddOrder(order6); 
	market.AddOrder(order7);
	market.AddOrder(order8); // Attempt to add invalid order
	*/

	/*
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
	*/

	/*
	PrintMatchPreview(market.CreateMatchPreviewForResource("Wood"));
	PrintMatchPreview(market.CreateMatchPreviewForResource("Stone"));
	PrintMatchPreview(market.CreateMatchPreviewForResource("Iron"));

	auto check = market.CreateTradeFromPreview(1, market.CreateMatchPreviewForResource("Wood"));
	PrintTradeInfo(market.CreateTradeFromPreview(2, market.CreateMatchPreviewForResource("Stone")));
	PrintTradeInfo(market.CreateTradeFromPreview(0, market.CreateMatchPreviewForResource("Wood")));

	PrintOrderInfo(market.FindOrderById(1));
	PrintOrderInfo(market.FindOrderById(2));

	if (check.trade.has_value() && check.status == TradeCreationStatus::Success)
	{
		market.ChangeQuantityIsOrders(check.trade.value());
	}

	PrintOrderInfo(market.FindOrderById(1));
	PrintOrderInfo(market.FindOrderById(2));
	*/


	return 0;
}