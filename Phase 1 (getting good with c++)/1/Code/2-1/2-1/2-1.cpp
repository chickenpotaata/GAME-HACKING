// 2-1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

enum class Operation{
    Add,
    Subtract,
    Multiply,
    Divide
};
struct Calculator {
    Calculator(Operation op = Operation::Add){
        operation = op;
    }
    int calculate(int a, int b) {
        int result;
        switch (operation) {
            case Operation::Add : {
                result = a + b;
            }break;
            case Operation::Subtract: {
                result = a - b;
            }break;
            case Operation::Multiply: {
                result = a * b;
            }break;
            case Operation::Divide: {
                result = a / b;
            }break;
            default: {
                result = 0;
            }break;
        }
        return result;
    }
    Operation operation;
};
int main()
{
    Operation op = Operation::Subtract;
    Calculator calc = Calculator(op);
    int result = calc.calculate(10, 20);
    std::printf("Result is: %d\n", result);
    std::printf("Operation is: %d\n", op);
}