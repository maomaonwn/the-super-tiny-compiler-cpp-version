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

struct CppExpr :  NewASTNode
{
};

struct CppNumberLiteral : CppExpr
{
	std::string value;
	
	void print(int indent = 0) const override;
};

struct CppStringLiteral : CppExpr
{
	std::string value;

	void print(int indent = 0) const override;
};

struct CppCallExpression : CppExpr
{
	std::string name;
	std::vector<std::unique_ptr<CppExpr>> arguments;
	
	void print(int indent = 0) const override;
};

struct CppStmt : NewASTNode
{
};

/// <summary>
/// 表达式语句
/// <remarks> 
/// 在C++中，表达式一定会返回一个值，所以可以理解为表达式就是一个值，但是程序的执行是依靠语句来依次执行的。
/// 所以“表达式+分号”才能执行，这构成了一个语句，叫表达式语句。
/// </remarks>
/// </summary>
struct CppExpressionStatement : CppStmt
{
	std::unique_ptr<CppExpr> expr;	//包含一个表达式

	void print(int indent = 0) const override;
};

struct NewProgram : NewASTNode
{
	std::vector<std::unique_ptr<CppStmt>> body;

	void print(int indent = 0) const override;
};

#pragma region JS AST

////数字字面量
//struct NewNumberLiteral : NewASTNode
//{
//	std::string value;
//	void print(int indent = 0) const override;
//};
//
////字符串字面量
//struct NewStringLiteral : NewASTNode
//{
//	std::string value;
//
//	void print(int indent = 0) const override;
//};
//
////标识符（例如：函数名、变量名等）
//struct Identifier : NewASTNode
//{
//	std::string name;
//
//	void print(int indent = 0) const override;
//};
//
////函数调用
//struct NewCallExpression : NewASTNode
//{
//	std::unique_ptr<Identifier> ident; 
//	std::vector<std::unique_ptr<NewASTNode>> params;
//
//	void print(int indent = 0) const override;
//};
//
////表达式语句
//struct ExpressionStatement : NewASTNode
//{
//	std::unique_ptr<NewCallExpression> callExpression;
//
//	void print(int indent = 0)const override;
//};
//
////新的根节点
//struct NewProgram : NewASTNode
//{
//	std::vector<std::unique_ptr<NewASTNode>> body;
//	
//	void print(int indent = 0) const override;
//};

#pragma endregion