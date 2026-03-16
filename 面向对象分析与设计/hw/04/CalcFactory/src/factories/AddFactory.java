package factories;

import operators.Operator;
import operators.OperatorAdd;

public class AddFactory extends OperatorFactory{
    @Override
    public Operator createOperator() {

        return new OperatorAdd();
    }
}
