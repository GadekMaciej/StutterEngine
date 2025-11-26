// MultiThreadingPractice.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

int Add(int InA, int InB)
{
    return InA + InB;
}

int FunctionTakingFunctionPointer(int(*SomeFunctionPointerParameter)(int, int))
{
    return SomeFunctionPointerParameter(5, 5);
}

int (*functionreturningfunctionpointer(int ina, int inb))(int, int)
{
    ina + inb;
    return Add;
}

int main()
{
    int (*FuncionPointer)(int, int) = &Add;
    int someInt = FuncionPointer(1, 2);
    std::cout << someInt << '\n';
    
    someInt = FunctionTakingFunctionPointer(&Add);
    std::cout << someInt << '\n';

    std::cout << "Hello World!\n";
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
