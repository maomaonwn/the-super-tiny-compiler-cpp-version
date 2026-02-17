#include "transformer.h"

TransformerVisitor::TransformerVisitor()
{
	new_ast = std::make_unique<NewProgram>();
}

#pragma region Visitor接口实现部分
void TransformerVisitor::enterProgram(Program * node, ASTNode * parent)
{
	std::cout << "Entering Program" << std::endl;

	map[node] = &(new_ast->body);
}

void TransformerVisitor::enterNumberLiteral(NumberLiteral * node, ASTNode * parent)
{
	std::cout << "Entering NumberLiteral" << std::endl;

	auto newNode = std::make_unique<CppNumberLiteral>();
	newNode->value = node->value;

	if (map.count(parent))
	{
		auto target = static_cast<std::vector<std::unique_ptr<CppExpr>>*>(map[parent]);
		target->push_back(std::move(newNode));
	}
}

void TransformerVisitor::enterStringLiteral(StringLiteral * node, ASTNode * parent)
{
	std::cout << "Entering StringLiteral" << std::endl;

	auto newNode = std::make_unique<CppStringLiteral>();
	newNode->value = node->value;

	if (map.count(parent))
	{
		auto target = static_cast<std::vector<std::unique_ptr<CppExpr>>*>(map[parent]);
		target->push_back(std::move(newNode));
	}
}

void TransformerVisitor::enterCallExpression(CallExpression * node, ASTNode * parent)
{
	std::cout << "Entering CallExpression" << std::endl;

	auto expression = std::make_unique<CppCallExpression>();
	expression->name = node->name;

	map[node] = &(expression->arguments);

	//判断是否需要包裹ExpressionStatement
	if (dynamic_cast<Program*>(parent))
	{
		auto stmt = std::make_unique<CppExpressionStatement>();
		stmt->expr = std::move(expression);
		
		auto parentBody = static_cast<std::vector<std::unique_ptr<CppStmt>>*>(map[parent]);
		parentBody->push_back(std::move(stmt));
	}
	else
	{
		//如果父节点也是CallExpression，直接放入参数列表
		auto parentArgs = static_cast<std::vector<std::unique_ptr<CppExpr>>*>(map[parent]);
		parentArgs->push_back(std::move(expression));
	}
}

void TransformerVisitor::exitProgram(Program*, ASTNode*){}

void TransformerVisitor::exitCallExpression(CallExpression*, ASTNode*){}

void TransformerVisitor::exitNumberLiteral(NumberLiteral*, ASTNode*){}

void TransformerVisitor::exitStringLiteral(StringLiteral * node, ASTNode * parent){}
#pragma endregion