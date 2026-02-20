#pragma once

#include<vector>
#include<memory>
#include "tokenizer.h"
#include "ast.h"

class Parser
{
public:
	std::unique_ptr<Program> parse(const std::vector<Tokenizer::Token>& tokens);

private:
	std::unique_ptr<ASTNode> walk(const std::vector<Tokenizer::Token>& tokens);

	size_t current = 0;
};