#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<memory>

struct ASTNode
{
	virtual ~ASTNode() = default;

	//µ÷ÊÔº¯Êý
	virtual void print(int indent = 0) const = 0;	
};

struct NumberLiteral : ASTNode
{
	std::string value;

	void print(int indent = 0)const override;
};

struct StringLiteral : ASTNode
{
	std::string value;

	void print(int indent = 0)const override;
};

struct CallExpression : ASTNode
{
	std::string name;
	std::vector<std::unique_ptr<ASTNode>> params;

	void print(int indent = 0)const override;
};

struct Program : ASTNode
{
	std::vector<std::unique_ptr<ASTNode>> body;

	void print(int indent = 0)const override;
};