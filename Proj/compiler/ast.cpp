#include "ast.h"

void NumberLiteral::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "NumberLiteral: " << value << std::endl;
}

void StringLiteral::print(int indent) const
{
	std::cout << std::string(indent, ' ') << "StringLiteral: " << value << std::endl;
}

void CallExpression::print(int indent) const
{
	std::cout << std::string(indent, ' ')
		<< "CallExpression: " << name << "(" << std::endl;

	for (const auto& p : params)
	{
		p->print(indent + 2);
	}

	std::cout << std::string(indent,' ') <<  ")" << std::endl;
}

void Program::print(int indent) const
{
	std::cout << "Program£¨Lisp Style AST£©" << std::endl;
	for (const auto& node : body)
	{
		node->print(indent + 2);
	}
}