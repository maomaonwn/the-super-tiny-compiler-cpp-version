#include<iostream>
#include"tokenizer.h"
#include"parser.h"
#include"traverser.h"

using namespace std;

int main()
{
	string input = "(add 2 (subtract 4 2))";

	cout << "------------------Tokens------------------" << endl;
	Tokenizer tokenizer;
	auto tokens = tokenizer.tokenize(input);
	for (auto& token : tokens)
	{
		cout << "token: " << token.type << "," << token.value << endl;
	}

	cout << "------------------ASTs------------------" << endl;
	Parser parser;
	auto ast = parser.parse(tokens);
	ast->print();

	cout << "--------------Traversing ASTs--------------" << endl;
	PrintVisitor visitor;
	Traverser::traverse(ast.get(), visitor);

	return 0;
}