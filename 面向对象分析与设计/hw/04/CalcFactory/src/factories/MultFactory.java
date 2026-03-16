package factories;

import operators.Operator;
import operators.OperatorMult;

public class MultFactory extends OperatorFactory{
    @Override
    public Operator createOperator() {

        return new OperatorMult();
    }
}
