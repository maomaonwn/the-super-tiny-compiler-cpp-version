#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <vector>

//新AST节点基类
struct NewASTNode
{
	virtual ~NewASTNode() = default;
	virtual void print(int indent = 0) const = 0;
};

//数字字面量
struct NewNumberLiteral : NewASTNode
{
	std::string value;
	void print(int indent = 0) const override;
};

//字符串字面量
struct NewStringLiteral : NewASTNode
{
	std::string value;

	void print(int indent = 0) const override;
};

//标识符（例如：函数名、变量名等）
struct Identifier : NewASTNode
{
	std::string name;

	void print(int indent = 0) const override;
};

//函数调用
struct NewCallExpression : NewASTNode
{
	std::unique_ptr<Identifier> ident; 
	std::vector<std::unique_ptr<NewASTNode>> params;

	void print(int indent = 0) const override;
};

//表达式语句
struct ExpressionStatement : NewASTNode
{
	std::unique_ptr<NewCallExpression> callExpression;

	void print(int indent = 0)const override;
};

//新的根节点
struct NewProgram : NewASTNode
{
	std::vector<std::unique_ptr<NewASTNode>> body;
	
	void print(int indent = 0) const override;
};

