#include "traverser.h"
#include<stdexcept>

void Traverser::traverse(ASTNode* node, Visitor& visitor)
{
	traverseNode(node, nullptr, visitor);
}

void Traverser::traverseArray(
	const std::vector<std::unique_ptr<ASTNode>>& array,
	ASTNode* parent,
	Visitor& visitor)
{
	//对每个子节点（vector类型）调用traverseNode
	for (const auto& child : array)
	{
		traverseNode(child.get(), parent, visitor);
	}
}

void Traverser::traverseNode(ASTNode* node, ASTNode* parent, Visitor& visitor)
{
	//Program
	if (auto program = dynamic_cast<Program*>(node))
	{
		//进入节点 -> 遍历子节点 -> 离开节点
		visitor.enterProgram(program, parent);
		traverseArray(program->body, node, visitor);	  //递归遍历
		visitor.exitProgram(program, parent);
		return;
	}

	//CallExpression
	if (auto call = dynamic_cast<CallExpression*>(node))
	{
		visitor.enterCallExpression(call, parent);
		traverseArray(call->params, node, visitor);  //递归遍历
		visitor.exitCallExpression(call, parent);
		return;
	}

	//NumberLiteral
	if (auto num = dynamic_cast<NumberLiteral*>(node))
	{
		visitor.enterNumberLiteral(num, parent);
		visitor.exitNumberLiteral(num, parent);
		return;
	}

	//StringLiteral
	if (auto str = dynamic_cast<StringLiteral*>(node))
	{
		visitor.enterStringLiteral(str, parent);
		visitor.exitStringLiteral(str, parent);
		return;
	}

	throw std::runtime_error("Unknown AST node type");
}