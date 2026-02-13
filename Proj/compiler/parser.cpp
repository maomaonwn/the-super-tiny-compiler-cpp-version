#include "parser.h"
#include <stdexcept>

std::unique_ptr<Program>
Parser::parse(const std::vector<Tokenizer::Token>& tokens)
{
	current = 0;

	auto program = std::make_unique<Program>();

	while (current < tokens.size())
	{
		program->body.push_back(walk(tokens));
	}

	return program;
}

std::unique_ptr<ASTNode>
Parser::walk(const std::vector<Tokenizer::Token>& tokens)
{
	const auto& token = tokens[current];

	//number
	if (token.type == "number")
	{
		current++;

		auto node = std::make_unique<NumberLiteral>();
		node->value = token.value;
		return node;
	}

	//string
	if (token.type == "string")
	{
		current++;

		auto node = std::make_unique<StringLiteral>();
		node->value = token.value;
		return node;
	}

	//CallExpression
	if (token.type == "paren" && token.value == "(")
	{
		current++;	//skip '('
		const auto& nameToken = tokens[current];
		auto node = std::make_unique<CallExpression>();
		node->name = nameToken.value;

		current++;	//skip name

		while (!(tokens[current].type == "paren" && 
			tokens[current].value == ")"))
		{
			//ตÝน้
			node->params.push_back(walk(tokens));
		}

		current++;	//skip ')'
		return node;
	}

	throw std::runtime_error("Unknown token type: " + token.type);
}