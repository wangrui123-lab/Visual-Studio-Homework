#include <iostream>
#include <queue>
#include<algorithm>
using namespace std;
struct TreeNode {
	char data;
	TreeNode* left;
	TreeNode* right;
	TreeNode(char val) :data(val), left(nullptr), right(nullptr) {}
};
//1.利用先序遍历方法创建一棵二叉树
TreeNode* createTree() {
	char ch;
	cin >> ch;
	if (ch == '#') {
		return nullptr;
	}
	TreeNode* root = new TreeNode(ch);
	root->left = createTree();
	root->right = createTree();
	return root;
}
//2.利用队列，层次遍历一个二叉树
void levelOrder(TreeNode* root) {
	if (root == nullptr)return;
	queue<TreeNode*>q;
	q.push(root);
	while (!q.empty()) {
		TreeNode* current = q.front();
		q.pop();
		cout << current->data << " ";
		if (current->left != nullptr) {
			q.push(current->left);
		}
		if (current->right != nullptr) {
			q.push(current->right);
		}
	}
	cout << endl;
}
//3.计算一棵二叉树的结点总数
int countNodes(TreeNode* root) {
	if (root == nullptr) {
		return 0;
	}
	return countNodes(root->left) + countNodes(root->right) + 1;
}
//4.计算一棵二叉树的叶子结点总数
int countLeaves(TreeNode* root) {
	if (root == nullptr) {
		return 0;
	}
	if (root->left == nullptr && root->right == nullptr) {
		return 1;
	}
	return countLeaves(root->left) + countLeaves(root->right);
}
//5.计算一棵二叉树的深度
int getDepth(TreeNode* root) {
	if (root == nullptr) {
		return 0;
	}
	int leftDepth=getDepth(root->left);
	int rightDepth = getDepth(root->right);
	return max(leftDepth, rightDepth) + 1;
}
void destroyTree(TreeNode* root) {
	if(root==nullptr)return;
	destroyTree(root->left);
	destroyTree(root->right);
	delete root;
}
int main()
{
	cout << "1.请输入二叉树的先序序列（含'#')";
	TreeNode* root = createTree();
	cout << "实验结果" << endl;
	cout << "2.层级遍历结果";
	levelOrder(root);
	cout << "3.结点总数" << countNodes(root) << endl;
	cout << "4.叶子结点总数" << countLeaves(root)<<endl;
	cout << "5.二叉树的深度" << getDepth(root) << endl;
	destroyTree(root);
	return 0;
}