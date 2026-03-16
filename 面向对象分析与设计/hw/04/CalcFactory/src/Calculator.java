import factories.*;
import operators.Operator;

public class Calculator {
    public static void main(String[] args) {
        OperatorFactory of;
        Operator op;

        of = new AddFactory();
        op = of.createOperator();
        op.setOperandA(15);
        op.setOperandB(1);
        System.out.println(op.getResult());

        of = new MinusFactory();
        op = of.createOperator();
        op.setOperandA(13.5);
        op.setOperandB(15.2);
        System.out.println(op.getResult());

        of = new MultFactory();
        op = of.createOperator();
        op.setOperandA(-46);
        op.setOperandB(8.7);
        System.out.println(op.getResult());

        of = new DivFactory();
        op = of.createOperator();
        op.setOperandA(24);
        op.setOperandB(12);
        System.out.println(op.getResult());

        of = new SqrtFactory();
        op = of.createOperator();
        op.setOperandA(13.5);

        System.out.println(op.getResult());

    }
}
