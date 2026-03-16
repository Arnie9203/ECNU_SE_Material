package factories;

import operators.Operator;
import operators.OperatorDiv;

public class DivFactory extends OperatorFactory{
    @Override
    public Operator createOperator() {

        return new OperatorDiv();
    }
}
