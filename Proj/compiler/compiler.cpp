#include "compiler.h"

std::string Compiler::compile(const std::string& input)
{
	// 1.Tokenizer: 词法分析
	Tokenizer tokenizer;
	auto tokens = tokenizer.tokenize(input);

	// 2.Parser: 语法分析，生成比较简单的Lisp AST
	Parser parser;
	auto lispAST = parser.parse(tokens);

	// 3.Transformer: 将Lisp AST变成Cpp AST，方便后续生成。
	TransformerVisitor transformer;
	Traverser::traverse(lispAST.get(), transformer);

	// 4.CodeGenerator: 根据新AST生成代码字符串
	Generator generator;
	std::string output = generator.generate(transformer.new_ast.get());

	return output;
}