public class AbsoluteDiscountOverThresholdStrategy extends PriceStrategy {
    private double threshold;
    private double cutoff;
    private int priority;

    public AbsoluteDiscountOverThresholdStrategy(double threshold, double cutoff, int priority) {
        this.threshold = threshold;
        this.cutoff = cutoff;
        this.priority = priority;
    }

    @Override
    public double calDiscount(double amount) {
        return amount > threshold ? cutoff : 0;
    }

}
