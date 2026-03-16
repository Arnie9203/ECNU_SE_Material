public class ConcreteSubject extends Subject {
    private int value;

    public void setValue(int value) {
        this.value = value;
        notifyObservers(value);
    }

    public int getValue() {
        return value;
    }
}