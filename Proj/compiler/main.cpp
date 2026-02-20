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


	/**
	 * ============================================================================
	 * 【结尾】和日常使用的C++编译器还有什么区别？
	 * ============================================================================
	 */

	// 1.什么是自举（Bootstrapping）？
	//传说中有个德国男爵曾经陷入了一个沼泽，情急之下男爵用手抓住自己的辫子（一说是靴带）往上拽，竟奇迹般地把自己拔了出来。
	//这个故事衍生出一句谚语，pull oneself up by one's bootstraps（用靴带把自己拉起来），用来形容几乎不可能完成的任务。
	//后来，在计算机领域中这句话被拿来形容了自举问题，因为这种问题逻辑上难以实现，非常棘手。
	//比如说，计算机开机，或者说硬件启动，需要软件来引导，而引导程序（后来被称为boot）本身也是软件，这种“先有鸡还是先有蛋”的悖论，就是自举难题。

	// 2.编译器也需要完成自举难题！
	//一个成熟的编译器，最终必须能够自己编译自己。这也是一种自举难题:D
	//在本项目中，我们想要实现一个C++编译器 X，实际上我们就需要让 X 的源代码在经过C++编译后，生成能够编译自身的一个编译器，并且最好能生成一个功能完全相同或者超越的编译器，这不仅是自举问题的完成、逻辑上的闭环，更是语言成熟度的体现。

	// 3.本项目能解决编译器自举吗？
	//还不能！T T
	//主要是因为这两点：
	// （1）目标语言
	//本项目目前是将Lisp变成C++，更准确地说只能算作是一个转译器Transpiler。
	//完整的Compiler还需要完成我们常说的后端部分：最后生成机器码或汇编语言，摆脱对高级语言环境的依赖。
	// （2）处理能力
	//目前本项目只能处理简单的函数调用，要实现自举，它还需要更强大一些！
	//为什么呢？
	//因为只有处理能力的增强，我们才能让本项目能够compile它自身，才能用Lisp完整描述如何解析Lisp。

	//当编译器处理能力增强到能够解决自举问题，且后端能直接与硬件对话时，
	//我们的编译器就可以真正地拉着自己的靴带，把自己从沼泽中拔出来了。

	/**
	 * ============================================================================
	 * 【TODO】后续或许会尝试继续扩展！希望项目能够对大家有所帮助，恭喜完成！※
	 * ============================================================================
	 */

	return 0;
}