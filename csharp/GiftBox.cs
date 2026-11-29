using System;

public class GiftBox : IDeliverable
{
    private bool _isPacked;

    public string BoxTitle { get; }
    public int SweetsCount { get; }

    public GiftBox(string boxTitle, int sweetsCount)
    {
        BoxTitle = boxTitle;
        SweetsCount = sweetsCount;
    }

    public bool IsReadyForDelivery => !_isPacked;

    public void PackForTakeaway(string customerName)
    {
        _isPacked = true;
        Console.WriteLine($"[Упаковка] Подарочный набор \"{BoxTitle}\" ({SweetsCount} шт.) перевязан лентой для клиента: {customerName}.");
    }
}
