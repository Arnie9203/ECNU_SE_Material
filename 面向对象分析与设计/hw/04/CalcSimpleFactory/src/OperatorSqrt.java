public class OperatorSqrt extends Operator{

    @Override
    double getResult() {
        if(operandA < 0){
            System.out.println("The input cannot be negative!");
            return 0;
        }
        return Math.sqrt(operandA);
    }

}
