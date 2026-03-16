public class Main {
    public static void main(String[] args) {
        ConcreteSubject subject = new ConcreteSubject();

        // 创建观察者
        DivObserver divObserver = new DivObserver(4);
        ModObserver modObserver = new ModObserver(3);

        // 注册观察者
        subject.attach(divObserver);
        subject.attach(modObserver);

        // 设置值并通知观察者
        subject.setValue(14);

    }
}