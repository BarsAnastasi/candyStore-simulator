// Курсовой проект "Разработка модели симулятора кондитерской"
// Автор: Барсукова А.А., студент группы ПИ-51.

#include <iostream>
#include <memory>
#include <vector>

#include "BakeryExceptions.hpp"
#include "IDeliverable.hpp"
#include "BaseDish.hpp"
#include "Dessert.hpp"
#include "Drink.hpp"
#include "GiftBox.hpp"
#include "OrderPricing.hpp"

// Пункт 2: Функция работает через интерфейс IDeliverable, не зная конкретных классов
void ProcessTakeawayItem(IDeliverable& item, std::string_view customer)
{
	if (item.IsReadyForDelivery())
	{
		item.PackForTakeaway(customer);
	}
}

// Пункт 5: Проверка типа во время выполнения (dynamic_cast)
void TryServeTakeaway(BaseDish& dish, std::string_view customer)
{
	if (auto* deliverable = dynamic_cast<IDeliverable*>(&dish))
	{
		ProcessTakeawayItem(*deliverable, customer);
	}
	else
	{
		throw NotDeliverableException(dish.GetName());
	}
}

int main()
{
	std::cout << "=== 1-3. Интерфейс IDeliverable и множественное наследование ===\n";
	{
		auto latteRecipe = std::make_shared<Recipe>("Латте", 1, 1);
		Drink latte("Карамельный латте", latteRecipe, 300, true);
		GiftBox macaronBox("Ассорти макаронс", 12);

		// Передаём объекты совершенно разных классов в одну функцию через интерфейс
		ProcessTakeawayItem(latte, "Анна");
		ProcessTakeawayItem(macaronBox, "Анна");
	}

	std::cout << "\n=== 4. Раннее и позднее связывание ===\n";
	{
		auto cakeRecipe = std::make_shared<Recipe>("Наполеон", 1, 1);
		std::unique_ptr<BaseDish> dishPtr = std::make_unique<Dessert>("Торт Наполеон", cakeRecipe, 180, true);

		// РАННЕЕ связывание: метод невиртуальный -> вызывается BaseDish::GetCategory() по типу указателя
		std::cout << "Раннее связывание (GetCategory):  " << dishPtr->GetCategory() << "\n";

		// ПОЗДНЕЕ связывание: метод виртуальный -> вызывается Dessert::Describe() по типу объекта
		std::cout << "Позднее связывание (Describe):    " << dishPtr->Describe() << "\n";
	}

	std::cout << "\n=== 5 & 7. dynamic_cast и перехват исключений (try / catch) ===\n";
	{
		auto teaRecipe = std::make_shared<Recipe>("Матча", 1, 1);
		auto tartRecipe = std::make_shared<Recipe>("Тарталетка", 1, 1);

		std::vector<std::unique_ptr<BaseDish>> orderItems;
		orderItems.push_back(std::make_unique<Drink>("Матча-латте", teaRecipe, 250, true));
		orderItems.push_back(std::make_unique<Dessert>("Клубничная тарталетка", tartRecipe, 120, false));

		for (const auto& item : orderItems)
		{
			try
			{
				TryServeTakeaway(*item, "Иван");
			}
			catch (const NotDeliverableException& e) // частное исключение первым, по const&
			{
				std::cout << "[Предупреждение] " << e.what() << " Подаём за столик.\n";
			}
			catch (const std::exception& e) // общее исключение последним
			{
				std::cout << "[Ошибка] " << e.what() << "\n";
			}
		}
	}

	std::cout << "\n=== 6 & 7. Конфигурирование объекта поведения и нарушение дедлайна ===\n";
	{
		// Статическое конфигурирование при создании
		CustomerOrder order("Елена", 500.0, std::make_unique<RegularPricing>());
		std::cout << "Политика 1: " << order.GetCurrentPolicyName()
			<< " -> Итого: " << order.Checkout(true) << " руб.\n";

		// Динамическое конфигурирование во время работы
		order.SetPricingStrategy(std::make_unique<HappyHourPricing>());
		std::cout << "Политика 2: " << order.GetCurrentPolicyName()
			<< " -> Итого: " << order.Checkout(true) << " руб.\n";

		// Нарушение правила предметной области (просроченный дедлайн)
		try
		{
			std::cout << "Пытаемся выдать заказ после дедлайна...\n";
			order.Checkout(false);
		}
		catch (const OrderDeadlineException& e)
		{
			std::cout << "[Перехвачено исключение] " << e.what() << "\n";
		}
		catch (const std::logic_error& e)
		{
			std::cout << "[Логическая ошибка] " << e.what() << "\n";
		}
	}

	return 0;
}
