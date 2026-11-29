using System;
using System.Collections.Generic;
using static System.Console;

class Program
{
    // Работа через интерфейс IDeliverable без знания конкретных классов
    static void ProcessTakeawayItem(IDeliverable item, string customer)
    {
        if (item.IsReadyForDelivery)
            item.PackForTakeaway(customer);
    }

    // Проверка типа во время выполнения (is / as)
    static void TryServeTakeaway(BaseDish dish, string customer)
    {
        if (dish is IDeliverable deliverable)
        {
            ProcessTakeawayItem(deliverable, customer);
        }
        else
        {
            throw new NotDeliverableException(dish.Name);
        }
    }

    public static void Main()
    {
        WriteLine("=== 1. Интерфейс IDeliverable и множественное наследование ===");
        var latte = new Drink("Карамельный латте", new Recipe("Латте", 1, 1), 300, true);
        var box = new GiftBox("Ассорти макаронс", 12);
        ProcessTakeawayItem(latte, "Анна");
        ProcessTakeawayItem(box, "Анна");

        WriteLine("\n=== 2. Раннее (new) и позднее (override) связывание ===");
        BaseDish dishRef = new Dessert("Торт Наполеон", new Recipe("Наполеон", 1, 1), 180, true);
        WriteLine($"Раннее связывание (new GetCategory):   {dishRef.GetCategory()}");
        WriteLine($"Позднее связывание (override Describe): {dishRef.Describe()}");

        WriteLine("\n=== 3. Сортировка по IComparable<BaseDish> ===");
        var menu = new List<BaseDish>
        {
            new Dessert("Эклер ванильный", new Recipe("Эклер", 1, 1), 90, true),
            new Drink("Американо", new Recipe("Американо", 1, 1), 200, true),
            new Dessert("Брауни шоколадный", new Recipe("Брауни", 1, 1), 130, true)
        };
        menu.Sort();
        foreach (var item in menu)
            WriteLine(" - " + item.Name);

        WriteLine("\n=== 4. Проверка типа (is / as), исключения и блок finally ===");
        var tart = new Dessert("Клубничная тарталетка", new Recipe("Тарталетка", 1, 1), 120, false);
        var maybeDeliverable = tart as IDeliverable;
        WriteLine($"Проверка через 'as': maybeDeliverable == null -> {maybeDeliverable == null}");

        try
        {
            TryServeTakeaway(tart, "Иван");
        }
        catch (NotDeliverableException e)
        {
            WriteLine($"[Перехвачено] {e.Message}");
        }
        finally
        {
            WriteLine("[finally] Запись о попытке выдачи зафиксирована в журнале смены.");
        }

        WriteLine("\n=== 5. Конфигурирование объекта поведения и нарушение дедлайна ===");
        var order = new CustomerOrder("Елена", 500.0, new RegularPricing());
        WriteLine($"Политика 1: {order.PricingStrategy.StrategyName} -> {order.Checkout(true)} руб.");

        order.PricingStrategy = new HappyHourPricing();
        WriteLine($"Политика 2: {order.PricingStrategy.StrategyName} -> {order.Checkout(true)} руб.");

        try
        {
            order.Checkout(false);
        }
        catch (OrderDeadlineException e)
        {
            WriteLine($"[Перехвачено] {e.Message}");
        }
        finally
        {
            WriteLine("[finally] Операция расчёта по заказу закрыта.");
        }
    }
}
