#include "new_ast.h"

void NewNumberLiteral::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "NumberLiteral: " << value << std::endl;
}

void NewStringLiteral::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "StringLiteral: " << value << std::endl;
}

void Identifier::print(int indent)const
{
	std::cout << std::string(indent, ' ') << "Identifier: " << name << std::endl;
}

void NewCallExpression::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "CallExression: " << ident->name << std::endl;

	for (const auto& p : params)
	{
		p->print(indent + 2);
	}
}

void ExpressionStatement::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "ExpressionStatement" << std::endl;
	callExpression->print(indent + 2);
}

void NewProgram::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "NewProgram" << std::endl;
	for (const auto& node : body)
	{
		node->print(indent + 2);
	}
}