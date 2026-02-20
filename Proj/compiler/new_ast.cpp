#include "new_ast.h"

void CppNumberLiteral::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "NumberLiteral: " << value << std::endl;
}

void CppStringLiteral::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "StringLiteral: " << value << std::endl;
}

void CppCallExpression::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "CallExpression: " << name << "(" <<std::endl;
	for (const auto& arg : arguments)
	{
		arg->print(indent + 2);
	}

	std::cout << std::string(indent, ' ') << ")" << std::endl;
}

void CppExpressionStatement::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "ExpressionStatement (Ends with ';')" << std::endl;
	expr->print(indent + 2);
}

void NewProgram::print(int indent) const
{
	std::cout << "NewProgram (Cpp Style AST£¬the new AST)" << std::endl;
	for (const auto& node : body)
	{
		node->print(indent + 2);
	}
}