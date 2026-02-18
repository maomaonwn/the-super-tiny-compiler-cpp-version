#include <iostream>
#include "tokenizer.h"
#include "parser.h"
#include "traverser.h"
#include "transformer.h"
#include "code_generator.h"

using namespace std;

int main()
{
	string input = "(add 2 (subtract 4 2))";

	cout << "----------------------Tokens----------------------" << endl;
	Tokenizer tokenizer;
	auto tokens = tokenizer.tokenize(input);
	for (auto& token : tokens)
	{
		cout << "token: " << token.type << "," << token.value << endl;
	}

	cout << "-----------------------ASTs-----------------------" << endl;
	Parser parser;
	auto ast = parser.parse(tokens);
	ast->print();

	cout << "-----------Here can traverse ASTs by the traverser-----------" << endl;
	PrintVisitor visitor;
	Traverser::traverse(ast.get(), visitor);  //traverser遍历旧ASTs

	cout << "----------------------New ASTs-----------------------" << endl;
	TransformerVisitor transformer;
	Traverser::traverse(ast.get(), transformer);  //traverser构造并遍历新ASTs
	cout << endl;
	transformer.new_ast->print();

	cout << "------------------- Generated Code-----------------------" << endl;
	Generator generator;
	string output = generator.generate(transformer.new_ast.get());
	cout << output << endl;

	return 0;
}