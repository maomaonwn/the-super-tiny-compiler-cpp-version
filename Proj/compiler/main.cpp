#include<iostream>
#include"tokenizer.h"
#include"parser.h"

using namespace std;

int main()
{
	string input = "(add 2 (subtract 4 2))";

	Tokenizer tokenizer;
	auto tokens = tokenizer.tokenize(input);

	Parser parser;
	auto ast = parser.parse(tokens);
	ast->print();

	return 0;
}