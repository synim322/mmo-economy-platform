#pragma once
#include <string>
#include <optional>

enum class TradeCreationStatus
{
	Success,
	NoMatch,
	InvalidTradeId,
	InvalidPreviewData
};


class Trade
{
private:
	int tradeId;
	int buyOrderId;
	int sellOrderId;
	std::string resourceName;
	int quantity;
	double price;
	double totalValue;
public:
	Trade(int baseTradeId,int baseBuyOrderId, int baseSellOrderId, std::string baseResourceName, int baseQuantity, double basePrice);
	int GetTradeId() const;
	int GetBuyOrderId() const;
	int GetSellOrderId() const;
	const std::string& GetResourceName() const;
	int GetQuantity() const;
	double GetPrice() const;
	double GetTotalValue() const;

	bool IsValid() const;
};

struct TradeCreationResult
{
	TradeCreationStatus status;
	std::optional<Trade> trade; // Use std::optional<Trade> to represent the trade if created successfully
};
