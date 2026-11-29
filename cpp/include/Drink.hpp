#pragma once

#include "BaseDish.hpp"
#include "IDeliverable.hpp"

class Drink final : public BaseDish, public IDeliverable
{
private:
	int m_volumeMl;
	bool m_isHot;
	bool m_isPacked{ false };

public:
	Drink();
	Drink(std::string_view name, std::shared_ptr<Recipe> recipe, int volumeMl, bool isHot);

	Drink(const Drink& other) = default;
	Drink& operator=(const Drink& other) = default;
	Drink(Drink&& other) noexcept = default;
	Drink& operator=(Drink&& other) noexcept = default;
	~Drink() noexcept override;

	std::string GetCategory() const { return "Напиток (Drink)"; }

	std::string GetServeWay() const override;
	std::string Describe() const override;
	std::unique_ptr<BaseDish> Clone() const override;

	// Реализация контракта IDeliverable
	void PackForTakeaway(std::string_view customerName) override;
	bool IsReadyForDelivery() const override;
};
