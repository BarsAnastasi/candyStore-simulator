#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

// Базовое логическое исключение (нарушение инвариантов программы)
class BakeryLogicError : public std::logic_error
{
public:
	explicit BakeryLogicError(std::string_view message)
		: std::logic_error(std::string(message))
	{}
};

// Исключение времени выполнения: нарушен дедлайн заказа (правило №4 из ЛР 2)
class OrderDeadlineException : public std::runtime_error
{
public:
	explicit OrderDeadlineException(std::string_view dishName)
		: std::runtime_error("Дедлайн истёк! Заказ \"" + std::string(dishName) + "\" провален, клиент уходит без оплаты.")
	{}
};

// Исключение времени выполнения: блюдо нельзя выдать навынос
class NotDeliverableException : public std::runtime_error
{
public:
	explicit NotDeliverableException(std::string_view dishName)
		: std::runtime_error("Блюдо \"" + std::string(dishName) + "\" слишком хрупкое — подаётся только в зале!")
	{}
};
