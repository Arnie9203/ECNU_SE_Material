public class Calculator {
    public static void main(String[] args) {
        OperatorFactory factory = new OperatorFactory();

        Operator op1 = factory.createOperator("+");
        op1.setOperandA(12.4);
        op1.setOperandB(15.5);
        System.out.println(op1.getResult());

        Operator op2 = factory.createOperator("-");
        op2.setOperandA(13);
        op2.setOperandB(122);
        System.out.println(op2.getResult());

        Operator op3 = factory.createOperator("*");
        op3.setOperandA(-231);
        op3.setOperandB(8.7);
        System.out.println(op3.getResult());

        Operator op4 = factory.createOperator("/");
        op4.setOperandA(1.5);
        op4.setOperandB(0.5);
        System.out.println(op4.getResult());

        Operator op5 = factory.createOperator("/");
        op5.setOperandA(13);
        op5.setOperandB(0);
        System.out.println(op5.getResult());

        Operator op6=factory.createOperator("sqrt");
        op6.setOperandA(25);
        System.out.println(op6.getResult());

        Operator op7 = factory.createOperator("sqrt");
        op7.setOperandA(-1);
        System.out.println(op7.getResult());
    }
}
