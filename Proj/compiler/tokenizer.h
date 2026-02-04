#pragma once
#include<string>
#include<vector>

class Tokenizer {
public:
	struct Token
	{
		std::string type;
		std::string value;
	};

	std::vector<Token> tokenize(const std::string& input);
};
