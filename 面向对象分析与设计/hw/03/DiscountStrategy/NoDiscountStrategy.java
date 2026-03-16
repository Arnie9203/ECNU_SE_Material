public class NoDiscountStrategy extends PriceStrategy {
    private int priority;

    public NoDiscountStrategy(int priority) {
        this.priority = priority;
    }

    @Override
    public double calDiscount(double amount) {
        return 0;
    }


}
