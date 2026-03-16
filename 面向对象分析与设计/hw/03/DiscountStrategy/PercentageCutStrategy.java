public class PercentageCutStrategy extends PriceStrategy {
    private double cutoffRate;
    private int priority;

    public PercentageCutStrategy(double cutoffRate, int priority) {
        this.cutoffRate = cutoffRate;
        this.priority = priority;
    }

    @Override
    public double calDiscount(double amount) {
        return amount * cutoffRate;
    }

}
