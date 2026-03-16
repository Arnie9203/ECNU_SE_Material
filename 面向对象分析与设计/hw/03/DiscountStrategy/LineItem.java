import java.util.ArrayList;
import java.util.List;

public class LineItem {
    private Item item;
    private int quantity;
    private List<PriceStrategy> strategyList;

    public LineItem(Item item, int quantity) {
        this.item = item;
        this.quantity = quantity;
        this.strategyList = new ArrayList<>();
    }

    public void addStrategy(PriceStrategy strategy) {
        strategyList.add(strategy);
    }

    public void removeStrategy(PriceStrategy strategy) {
        strategyList.remove(strategy);
    }

    public double getSubOriginalTotal() {
        return item.getPrice() * quantity;
    }

    public double getSubDiscountedTotal() {
        double originalTotal = getSubOriginalTotal();
        PriceStrategy bestStrategy = strategyList.stream()
                .max((s1, s2) -> Integer.compare(s1.getPriority(), s2.getPriority()))
                .orElse(new NoDiscountStrategy(0));
        return originalTotal - bestStrategy.calDiscount(originalTotal);
    }

    public void changeQuantity(int amount) {
        this.quantity = amount;
    }
}
