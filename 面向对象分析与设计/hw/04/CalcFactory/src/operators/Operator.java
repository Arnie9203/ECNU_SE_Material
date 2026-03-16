package operators;


public abstract class Operator {
    protected double operandA;
    protected double operandB;

    public Operator() {

        operandA = operandB = 0;

    }

    public double getOperandA() {

        return operandA;

    }

    public void setOperandA(double operandA) {

        this.operandA = operandA;

    }

    public double getOperandB() {

        return operandB;

    }

    public void setOperandB(double operandB) {

        this.operandB = operandB;

    }

    public abstract double getResult();

}
