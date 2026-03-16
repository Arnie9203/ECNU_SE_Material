package factories;

import operators.Operator;
import operators.OperatorSqrt;

public class SqrtFactory extends OperatorFactory{
    @Override
    public Operator createOperator() {

        return new OperatorSqrt();
    }
}
