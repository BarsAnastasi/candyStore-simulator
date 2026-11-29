#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include "Recipe.hpp"

class BaseDish;

class OrderBoard
{
public:
	void AnnounceDish(const BaseDish& dish) const;
};

class BaseDish
{
private:
	inline static int s_dishCount = 0;

	std::string m_name;
	std::shared_ptr<Recipe> m_recipe;

protected:
	std::string FormatHeader() const;

	BaseDish(const BaseDish& other);
	BaseDish& operator=(const BaseDish& other);

	BaseDish(BaseDish&& other) noexcept = default;
	BaseDish& operator=(BaseDish&& other) noexcept = default;

public:
	BaseDish();
	BaseDish(std::string_view name, std::shared_ptr<Recipe> recipe);
	virtual ~BaseDish() noexcept;

	static int GetDishCount() { return s_dishCount; }

	// НЕВИРТУАЛЬНЫЙ метод для демонстрации раннего связывания
	std::string GetCategory() const { return "Блюдо кондитерской (BaseDish)"; }

	// Чисто виртуальные методы
	virtual std::string GetServeWay() const = 0;
	virtual std::unique_ptr<BaseDish> Clone() const = 0;

	// ВИРТУАЛЬНЫЙ метод для демонстрации позднего связывания
	virtual std::string Describe() const;
	void PrintInfo() const;

	std::string_view GetName() const { return m_name; }
	void ChangeRecipeName(std::string_view newName);
	void SendToBoard(const OrderBoard& board) const;
};
