public abstract class PriceStrategy {
    protected int priority;

    public int getPriority() {
        return priority;
    }

    public abstract double calDiscount(double amount);
}
