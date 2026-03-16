public class ModObserver extends Observer {
    private final int modulus;

    public ModObserver(int modulus) {
        this.modulus = modulus;
    }

    @Override
    public void update(int value) {
        System.out.println(value + " mod " + modulus + " is " + value % modulus);
    }
}