package factories;

import operators.Operator;
import operators.OperatorMinus;

public class MinusFactory extends OperatorFactory{
    @Override
    public Operator createOperator() {

        return new OperatorMinus();
    }
}
