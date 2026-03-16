public class DivObserver extends Observer {
    private final int divisor;

    public DivObserver(int divisor) {
        this.divisor = divisor;
    }

    @Override
    public void update(int value) {
        System.out.println(value + " div " + divisor + " is " + value / divisor);
    }
}