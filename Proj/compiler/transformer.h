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
    std::unordered_map<ASTNode*, void*> map;  //void*: Cpp风格的AST中目前涉及了三层继承关系，又因为用到容器，转换关系就比较复杂，有些转换就没有成功，比如说                                                       CppStmt、CppExpr -> NewASTNode的转换。所以这里使用了void*来存储，实现通用性。
                                              //没有继承关系或者和Lisp一样只有两层继承关系的AST，可以直接使用具体类型的指针来存储，比如说写vector<unique_ptr<NewASTNode>>*

    //构造函数
    TransformerVisitor();

    //Visitor 接口实现
    void enterProgram(Program* node, ASTNode* parent) override;
    void enterNumberLiteral(NumberLiteral* node, ASTNode* parent) override;
    void enterStringLiteral(StringLiteral* node, ASTNode* parent) override;
    void enterCallExpression(CallExpression* node, ASTNode* parent) override;

    //退出节点时，本项目里没有打算写操作
    void exitProgram(Program* node, ASTNode* parent) override;
    void exitCallExpression(CallExpression* node, ASTNode* parent) override;
    void exitNumberLiteral(NumberLiteral* node, ASTNode* parent) override;
    void exitStringLiteral(StringLiteral* node, ASTNode* parent) override;
};