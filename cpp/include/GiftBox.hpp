#pragma once

#include <iostream>
#include <string>
#include <string_view>
#include "IDeliverable.hpp"

// Независимый класс подарочного набора, также реализующий IDeliverable
class GiftBox : public IDeliverable
{
private:
	std::string m_boxTitle;
	int m_sweetsCount;
	bool m_isPacked{ false };

public:
	GiftBox(std::string_view title, int sweetsCount)
		: m_boxTitle(title), m_sweetsCount(sweetsCount)
	{
	}

	~GiftBox() noexcept override = default;

	void PackForTakeaway(std::string_view customerName) override
	{
		m_isPacked = true;
		std::cout << "[Упаковка] Подарочный набор \"" << m_boxTitle << "\" ("
			<< m_sweetsCount << " шт.) перевязан лентой для клиента: " << customerName << ".\n";
	}

	bool IsReadyForDelivery() const override
	{
		return !m_isPacked;
	}
};
