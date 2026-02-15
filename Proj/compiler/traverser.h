#pragma once
#include "ast.h"
#include "visitor.h"

//<summary>
//AST遍历器，按顺序遍历每个AST节点，并在访问时执行对应逻辑。
//</summary>

class Traverser
{
public:
	/// <summary>
	/// 遍历器入口函数，从根节点开始遍历AST
	/// </summary>
	/// <param name="node"></param>
	/// <param name="visitor"></param>
	static void traverse(ASTNode* node, Visitor& visitor);

	/// <summary>
	/// 真正处理一个节点数组的函数
	/// </summary>
	/// <remarks>因为会遇到vector<ASTNode>类型，比如说CallExpression中有多个参数，Program中有多个body等情况</remarks>
	/// <param name="array"></param>
	/// <param name="parent"></param>
	/// <param name="visitor"></param>
	static void traverseArray(
		const std::vector<std::unique_ptr<ASTNode>>& array, 
		ASTNode* parent, 
		Visitor& visitor);

	/// <summary>
	/// 真正处理一个节点的函数
	/// </summary>
	/// <remarks>根据节点类型调用不同的访问方法，并递归遍历节点的子节点</remarks>
	/// <param name="node"></param>
	/// <param name="parent"></param>
	/// <param name="visitor"></param>
	static void traverseNode(ASTNode* node, ASTNode* parent, Visitor& visitor);
};