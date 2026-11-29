using System;

public class BakeryLogicException : Exception
{
    public BakeryLogicException(string message) : base(message) { }
}

public class OrderDeadlineException : Exception
{
    public OrderDeadlineException(string dishName)
        : base($"Дедлайн истёк! Заказ \"{dishName}\" провален, клиент уходит без оплаты.") { }
}

public class NotDeliverableException : Exception
{
    public NotDeliverableException(string dishName)
        : base($"Блюдо \"{dishName}\" слишком хрупкое — подаётся только в зале!") { }
}
