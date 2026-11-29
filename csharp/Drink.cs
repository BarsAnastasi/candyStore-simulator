using System;

public sealed class Drink : BaseDish, IDeliverable
{
    private bool _isPacked;

    public int VolumeMl { get; }
    public bool IsHot { get; }

    public Drink(string name, Recipe recipe, int volumeMl, bool isHot)
        : base(name, recipe)
    {
        VolumeMl = volumeMl > 0 ? volumeMl : 250;
        IsHot = isHot;
    }

    public new string GetCategory() => "Напиток (Drink)";

    public override string ServeWay =>
        IsHot ? "в керамической кружке" : "в высоком стакане с трубочкой";

    public override string Describe()
    {
        string temp = IsHot ? "Горячий" : "Холодный";
        return $"{temp} напиток ({VolumeMl} мл, {ServeWay}) -> {FormatHeader()}";
    }

    public bool IsReadyForDelivery => !_isPacked;

    public void PackForTakeaway(string customerName)
    {
        _isPacked = true;
        Console.WriteLine($"[Упаковка] Напиток \"{Name}\" налит в стакан с крышкой для клиента: {customerName}.");
    }
}
