import java.util.ArrayList;
import java.util.Date;
import java.util.List;

public class Sale {
    private List<LineItem> lineItemList;
    private List<PriceStrategy> strategyList; // Sale级别的折扣策略
    private Date date;

    public Sale() {
        this.lineItemList = new ArrayList<>();
        this.strategyList = new ArrayList<>();
        this.date = new Date();
    }

    public void addLineItem(LineItem lineItem) {
        lineItemList.add(lineItem);
    }

    public void addStrategy(PriceStrategy strategy) {
        strategyList.add(strategy);
    }

    public void removeStrategy(PriceStrategy strategy) {
        strategyList.remove(strategy);
    }

    public double getOriginalTotal() {
        return lineItemList.stream().mapToDouble(LineItem::getSubOriginalTotal).sum();
    }

    public double getDiscountedTotal() {
        // 计算所有 LineItem 的折后总价
        double lineItemsDiscountedTotal = lineItemList.stream().mapToDouble(LineItem::getSubDiscountedTotal).sum();

        // 计算 Sale 级别的最优折扣
        PriceStrategy bestStrategy = strategyList.stream()
                .max((s1, s2) -> Integer.compare(s1.getPriority(), s2.getPriority()))
                .orElse(new NoDiscountStrategy(0));
        double saleDiscount = bestStrategy.calDiscount(lineItemsDiscountedTotal);

        return lineItemsDiscountedTotal - saleDiscount;
    }
}
