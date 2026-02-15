#include"visitor.h"

void PrintVisitor::enterProgram(Program*, ASTNode*)
{
	std::cout << "Entering Program" << std::endl;
}

void PrintVisitor::enterCallExpression(CallExpression*, ASTNode*)
{
	std::cout << "Entering CallExpression" << std::endl;
}

void PrintVisitor::enterNumberLiteral(NumberLiteral*, ASTNode*)
{
	std::cout << "Entering NumberLiteral" << std::endl;
}

void PrintVisitor::enterStringLiteral(StringLiteral*, ASTNode*)
{
	std::cout << "Entering StringLiteral" << std::endl;
}