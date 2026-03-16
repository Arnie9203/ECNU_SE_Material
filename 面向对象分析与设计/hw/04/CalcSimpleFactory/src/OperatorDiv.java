public class OperatorDiv extends Operator{

    @Override
    double getResult() {

        if (operandB == 0){

            System.out.println("divided by zero");

            return 0;

        }

        return operandA / operandB;
    }

}
