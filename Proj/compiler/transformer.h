#pragma once
#include "visitor.h"
#include "ast.h"      
#include "new_ast.h"  
#include <unordered_map>
#include <memory>
#include <vector>

class TransformerVisitor : public Visitor
{
public:
    std::unique_ptr<NewProgram> new_ast;

    //映射表：旧AST节点 -> 新AST容器的指针
    std::unordered_map<ASTNode*, std::vector<std::unique_ptr<NewASTNode>>*> map;

    //构造函数
    TransformerVisitor();

    //Visitor 接口实现
    void enterProgram(Program* node, ASTNode* parent) override;
    void enterNumberLiteral(NumberLiteral* node, ASTNode* parent) override;
    void enterStringLiteral(StringLiteral* node, ASTNode* parent) override;
    void enterCallExpression(CallExpression* node, ASTNode* parent) override;

    //退出节点时不需要操作，但必须覆盖纯虚函数
    void exitProgram(Program* node, ASTNode* parent) override;
    void exitCallExpression(CallExpression* node, ASTNode* parent) override;
    void exitNumberLiteral(NumberLiteral* node, ASTNode* parent) override;
    void exitStringLiteral(StringLiteral* node, ASTNode* parent) override;
};