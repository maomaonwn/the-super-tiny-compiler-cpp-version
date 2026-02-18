#include <iostream>
#include "tokenizer.h"
#include "parser.h"
#include "traverser.h"
#include "transformer.h"
#include "code_generator.h"
#include "compiler.h"

using namespace std;

int main()
{
	string input = "(add 2 (subtract 4 2))";

#pragma region 编译器流程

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

#pragma endregion

	//现在，我们就制作完成一个编译器了！
	//以上的步骤，我们可以包装在一个compile方法里。（在本项目中，6-compile文件夹里有这样去做）

	cout << R"(
--------------------------------
|    Compile Function TEST!    |
--------------------------------)" << endl;
	cout << Compiler::compile(input);

	return 0;
}