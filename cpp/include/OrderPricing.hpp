#pragma once

#include <memory>
#include <string>
#include <string_view>
#include "BakeryExceptions.hpp"

// Интерфейс стратегии расчёта стоимости заказа
class IPricingStrategy
{
public:
	virtual ~IPricingStrategy() noexcept = default;
	virtual double CalculateTotal(double basePrice, bool isBeforeDeadline) const = 0;
	virtual std::string GetStrategyName() const = 0;
};

// Реализация 1: Стандартный тариф (если дедлайн просрочен — бросает исключение)
class RegularPricing : public IPricingStrategy
{
public:
	double CalculateTotal(double basePrice, bool isBeforeDeadline) const override
	{
		if (!isBeforeDeadline)
		{
			throw OrderDeadlineException("Текущий заказ");
		}
		return basePrice;
	}

	std::string GetStrategyName() const override { return "Стандартный тариф (100%)"; }
};

// Реализация 2: Счастливые часы (скидка 20% при подаче вовремя)
class HappyHourPricing : public IPricingStrategy
{
public:
	double CalculateTotal(double basePrice, bool isBeforeDeadline) const override
	{
		if (!isBeforeDeadline)
		{
			throw OrderDeadlineException("Текущий заказ (Счастливые часы)");
		}
		return basePrice * 0.8;
	}

	std::string GetStrategyName() const override { return "Тариф «Счастливые часы» (-20%)"; }
};

// Конфигурируемый объект — Заказ клиента
class CustomerOrder
{
private:
	std::string m_customerName;
	double m_basePrice;
	std::unique_ptr<IPricingStrategy> m_pricingStrategy;

public:
	CustomerOrder(std::string_view customer, double basePrice, std::unique_ptr<IPricingStrategy> strategy)
		: m_customerName(customer), m_basePrice(basePrice), m_pricingStrategy(std::move(strategy))
	{
		if (basePrice < 0.0)
		{
			throw BakeryLogicError("Цена заказа не может быть отрицательной!");
		}
	}

	// Динамическая смена поведения во время работы программы
	void SetPricingStrategy(std::unique_ptr<IPricingStrategy> newStrategy)
	{
		m_pricingStrategy = std::move(newStrategy);
	}

	double Checkout(bool isBeforeDeadline) const
	{
		return m_pricingStrategy->CalculateTotal(m_basePrice, isBeforeDeadline);
	}

	std::string GetCurrentPolicyName() const
	{
		return m_pricingStrategy->GetStrategyName();
	}
};
