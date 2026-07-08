#include <iostream>
#include <string>
#include "Wallet.h"
#include "Agent.h"
#include "Transaction.h"
#include "Order.h"
#include "Market.h"
#include <vector>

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

void PrintBestBuyOrders(const Market& market)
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

void PrintBestSellOrders(const Market& market)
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

int main()
{
	/* if (true)
	{
		Player player1("Nikit");
		Player player2("Alex");
		Player player3("Bob");

		player1.TakeDamage(20);
		player2.AddExperience(50);
		player3.Heal(10);
		
		player1.PrintInfo();
		player2.PrintInfo();
		player3.PrintInfo();
	}
	*/

	//Player originalPlayer("Original");
	//Player copiedPlayer = originalPlayer; // Copy constructor

	/*
	copiedPlayer.SetName("Copied");
	copiedPlayer.TakeDamage(30);

	originalPlayer.PrintInfo();
	copiedPlayer.PrintInfo(); 
	*/

	//PrintPlayerInfo(originalPlayer);
	//PrintPlayerInfo2(originalPlayer);
	
	/*Agent agent1(1, "Agent1", 100);
	Agent agent2(2, "Agent2", 50);

	Transaction transaction(&agent1, &agent2, 1, 30);

	TransactionResult result1 = transaction.ProcessTransaction();
	agent1.PrintInfo();
	agent2.PrintInfo();	
	PrintTransactionResult(result1);

	TransactionResult result1Repeat = transaction.ProcessTransaction(); // Attempt to process the same transaction again
	agent1.PrintInfo();
	agent2.PrintInfo();
	PrintTransactionResult(result1Repeat);

	Transaction transaction2(&agent1, &agent2, 2, 10000); // Insufficient funds

	TransactionResult result2 = transaction2.ProcessTransaction();
	agent1.PrintInfo();
	agent2.PrintInfo();
	PrintTransactionResult(result2);

	Transaction transaction3(&agent1, &agent2, 3, 0); // Invalid amount

	TransactionResult result3 = transaction3.ProcessTransaction();
	agent1.PrintInfo();
	agent2.PrintInfo();
	PrintTransactionResult(result3);

	Transaction transaction4(nullptr, &agent2, 4, 20);

	TransactionResult result4 = transaction4.ProcessTransaction();
	agent2.PrintInfo();
	PrintTransactionResult(result4);


	Transaction transaction5(&agent1, nullptr, 5, 20);

	TransactionResult result5 = transaction5.ProcessTransaction();
	agent1.PrintInfo();
	PrintTransactionResult(result5);


	Transaction transaction6(nullptr, nullptr, 6, 20);

	TransactionResult result6 = transaction6.ProcessTransaction();
	PrintTransactionResult(result6);
	*/

	Agent agent1(123, "Agent1", 100);
	Agent agent2(456, "Agent2", 50);

	agent1.PrintInfo();
	agent2.PrintInfo();

	Order order1(1, agent1.GetId(), "Resource1", 10, 150, OrderType::BUY);
	Order order2(2, agent1.GetId(), "Resource2", -100, 50, OrderType::SELL);
	Order order3(3, agent1.GetId(), "", 20, 200, OrderType::BUY);
	Order order4(4, agent1.GetId(), "Resource3", 15, 75, OrderType::SELL);
	Order order5(4, agent1.GetId(), "Resource4", 5, 75, OrderType::BUY); // Duplicate order ID
	Order order6(5, agent2.GetId(), "Resource5", 10, 100, OrderType::SELL);
	Order order7(6, agent2.GetId(), "Resource6", 20, 200, OrderType::BUY);

	Market market;

	PrintAddOrderResult(market.AddOrder(order1));
	PrintAddOrderResult(market.AddOrder(order2));
	PrintAddOrderResult(market.AddOrder(order3));
	PrintAddOrderResult(market.AddOrder(order4));
	PrintAddOrderResult(market.AddOrder(order5)); // Attempt to add duplicate order ID
	PrintAddOrderResult(market.AddOrder(order6)); 
	PrintAddOrderResult(market.AddOrder(order7));

	PrintAllOrders(market.GetAllOrders());

	Order* foundOrder = market.FindOrderById(1);

	PrintOrderInfo(foundOrder);

	const Market& constMarket = market;

	const Order* constFoundOrder = constMarket.FindOrderById(4);

	PrintOrderInfo(constFoundOrder);
	
	const Order* constNotFoundOrder = constMarket.FindOrderById(999);

	PrintOrderInfo(constNotFoundOrder);

	PrintMarketSummary(market);

	PrintBestBuyOrders(market);
	PrintBestSellOrders(market);

	return 0;
}

