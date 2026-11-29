public interface IDeliverable
{
    void PackForTakeaway(string customerName);
    bool IsReadyForDelivery { get; }
}
