#pragma once
#include "ast.h"

/// <summary>
/// 设计访问者模式（Visitor Pattern）中的Visitor接口，定义了访问AST节点时的操作。
/// </summary>

struct Visitor
{
	//Program
	virtual void enterProgram(Program* node,ASTNode* parent){}	//当进入一个节点时调用enter
	virtual void exitProgram(Program* node,ASTNode* parent){}	//当离开一个节点时调用exit

	//CallExpression
	virtual void enterCallExpression(CallExpression* node,ASTNode* parent){}
	virtual void exitCallExpression(CallExpression* node, ASTNode* parent) {}

	//NumberLiteral
	virtual void enterNumberLiteral(NumberLiteral* node,ASTNode* parent){}
	virtual void exitNumberLiteral(NumberLiteral* node, ASTNode* parent) {}

	//StringLiteral
	virtual void enterStringLiteral(StringLiteral* node,ASTNode* parent){}
	virtual void exitStringLiteral(StringLiteral* node, ASTNode* parent) {}

	virtual ~Visitor() = default;
};

/// <summary>
/// 简单的调试Visitor，仅增加了打印语句
/// </summary>
struct PrintVisitor : Visitor
{
	void enterProgram(Program*, ASTNode*) override;

	void enterCallExpression(CallExpression*, ASTNode*) override;

	void enterNumberLiteral(NumberLiteral*, ASTNode*) override;

	void enterStringLiteral(StringLiteral*, ASTNode*) override;
};
