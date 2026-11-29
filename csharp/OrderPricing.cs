public interface IPricingStrategy
{
    double CalculateTotal(double basePrice, bool isBeforeDeadline);
    string StrategyName { get; }
}

public class RegularPricing : IPricingStrategy
{
    public string StrategyName => "Стандартный тариф (100%)";

    public double CalculateTotal(double basePrice, bool isBeforeDeadline)
    {
        if (!isBeforeDeadline)
            throw new OrderDeadlineException("Текущий заказ");
        return basePrice;
    }
}

public class HappyHourPricing : IPricingStrategy
{
    public string StrategyName => "Тариф «Счастливые часы» (-20%)";

    public double CalculateTotal(double basePrice, bool isBeforeDeadline)
    {
        if (!isBeforeDeadline)
            throw new OrderDeadlineException("Текущий заказ (Счастливые часы)");
        return basePrice * 0.8;
    }
}

public class CustomerOrder
{
    public string CustomerName { get; }
    public double BasePrice { get; }
    public IPricingStrategy PricingStrategy { get; set; }

    public CustomerOrder(string customerName, double basePrice, IPricingStrategy strategy)
    {
        if (basePrice < 0)
            throw new BakeryLogicException("Цена заказа не может быть отрицательной!");

        CustomerName = customerName;
        BasePrice = basePrice;
        PricingStrategy = strategy;
    }

    public double Checkout(bool isBeforeDeadline) =>
        PricingStrategy.CalculateTotal(BasePrice, isBeforeDeadline);
}
