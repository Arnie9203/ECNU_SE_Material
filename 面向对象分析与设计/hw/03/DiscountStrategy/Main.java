public class Main {
    public static void main(String[] args) {
        // 创建商品
        Item item1 = new Item("Laptop", 1000);
        Item item2 = new Item("Phone", 500);

        // 创建 LineItem
        LineItem lineItem1 = new LineItem(item1, 2);
        LineItem lineItem2 = new LineItem(item2, 3);

        // 为 LineItem 添加折扣策略
        lineItem1.addStrategy(new AbsoluteDiscountOverThresholdStrategy(1500, 200, 1));
        lineItem1.addStrategy(new PercentageCutStrategy(0.1, 2)); // 优先级更高
        lineItem2.addStrategy(new PercentageCutStrategy(0.05, 1));

        // 创建 Sale
        Sale sale = new Sale();
        sale.addLineItem(lineItem1);
        sale.addLineItem(lineItem2);

        // 为 Sale 添加折扣策略
        sale.addStrategy(new AbsoluteDiscountOverThresholdStrategy(3000, 300, 1)); // 总价满3000减300
        sale.addStrategy(new PercentageCutStrategy(0.15, 2)); // 优先级更高，15%折扣

        // 打印结果
        System.out.println("Original Total: " + sale.getOriginalTotal());
        System.out.println("Discounted Total: " + sale.getDiscountedTotal());
    }
}
