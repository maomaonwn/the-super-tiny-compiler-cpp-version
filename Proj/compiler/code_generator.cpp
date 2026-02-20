#include "code_generator.h"

std::string Generator::generate(NewASTNode* node)
{
	// 1.处理Program
	if (auto p = dynamic_cast<const NewProgram*>(node))
	{
		std::string result = "";
		for (const auto& stmt : p->body)
		{
			result += generate(stmt.get()) + "\n";  //每个语句换行
		}
		return result;
	}

	// 2.处理ExpressionStatement（语句包装器）
	if (auto es = dynamic_cast<const CppExpressionStatement*>(node))
	{
		return generate(es->expr.get()) + ";";
	}

	// 3.处理CallExpression
	if (auto call = dynamic_cast<const CppCallExpression*>(node))
	{
		std::string code = call->name + "(";	//函数名 + 左括号

		for (size_t i = 0; i < call->arguments.size(); ++i)
		{
			code += generate(call->arguments[i].get());	
			if (i < call->arguments.size() - 1)
			{
				code += ",";	//参数之间逗号分隔
			}
		}

		return code + ")";	//右括号
	}

	// 4.处理NumberLiteral
	if (auto num = dynamic_cast<const CppNumberLiteral*>(node))
	{
		return num->value;	
	}

	// 5.处理StringLiteral
	if (auto string = dynamic_cast<const CppStringLiteral*>(node))
	{
		return "\"" + string->value + "\"";	 //多加双引号包裹字符串
	}

	return "";	//默认返回空字符串
}