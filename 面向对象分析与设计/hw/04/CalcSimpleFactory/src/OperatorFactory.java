public class OperatorFactory {
    Operator createOperator(String type){
        switch (type){
            case "+":{
                return new OperatorAdd();
            }
            case "-":{
                return new OperatorMinus();
            }
            case "*":{
                return new OperatorMult();
            }
            case "/":{
                return new OperatorDiv();
            }
            case "sqrt":{
                return new OperatorSqrt();
            }
            default:{
                return null;
            }
        }
    }
}
