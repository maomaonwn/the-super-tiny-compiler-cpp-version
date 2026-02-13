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

	void print(int indent = 0)const override 
	{
		std::cout << std::string(indent, ' ') << "NumberLiteral: " << value << std::endl;
	}
};

struct StringLiteral : ASTNode
{
	std::string value;

	void print(int indent = 0)const override
	{
		std::cout << std::string(indent, ' ') << "StringLiteral: " << value << std::endl;
	}
};

struct CallExpression : ASTNode
{
	std::string name;
	std::vector<std::unique_ptr<ASTNode>> params;

	void print(int indent = 0)const override
	{
		std::cout<<std::string(indent,' ')
			<< "CallExpression: " << name << std::endl;

		for (const auto& p : params)
		{
			p->print(indent + 2);
		}
	}
};

struct Program : ASTNode
{
	std::vector<std::unique_ptr<ASTNode>> body;

	void print(int indent = 0)const override
	{
		std::cout << "Program" << std::endl;
		for (const auto& node : body)
		{
			node->print(indent + 2);
		}
	}
};