#include <iostream>

template <typename T>
class Tree {
	class Node {
		std::unique_ptr<T> data_;
		std::unique_ptr<Node> left_, right_;
	public:
		Node(T value)
			:data_(std::make_unique<T>(value)), left_(), right_() {
		}
		T getData() const { return *data_; }
		std::unique_ptr<Node>& getLeft() { return left_; }
		std::unique_ptr<Node>& getRight() { return right_; }
	};

	std::unique_ptr<Node> root_;
public:
	Tree() :root_() {}

	Tree& append(T value) {
		append(root_, value);
		return *this;
	}

	void append(std::unique_ptr<Node>& node, T value) {
		if (!node) {
			node = std::make_unique<Node>(value);
			return;
		}
		if (value < node->getData()) append(node->getLeft(), value);
		else if (value > node->getData()) append(node->getRight(), value);
	}

	void preOrder(const std::unique_ptr<Node>& node) const {
		if (!node) return;

		std::cout << node->getData() << ' ';
		preOrder(node->getLeft());
		preOrder(node->getRight());
	}

	const Tree& preOrder() const {
		preOrder(root_);
		std::cout << '\n';
		return *this;
	}
};


int main() {
	system("chcp 1251");

	Tree<int> tree;
	tree.append(18).append(99).append(2).append(-19).append(20).append(44).append(-5).append(0)
		.append(1).append(88).append(-3).append(3).append(90);
	tree.preOrder();
}