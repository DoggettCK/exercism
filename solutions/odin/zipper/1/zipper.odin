package zipper

// A Binary Tree representation
Tree :: ^Node

// A single Node within the Binary Tree
Node :: struct {
	value: int,
	left:  Tree,
	right: Tree,
}

// The Zipper data structure that keeps track of the focus and the previous operations.
Zipper :: struct {
	tree:  Tree,
	trail: Trail,
}

// The set of previous operations applied to the tree.
Trail :: ^Step

// A single operation applied to the tree.
Step :: struct {
	action: Action,
	value:  int,
	tree:   Tree,
	next:   Trail,
}

// The possible operations applied to the tree.
Action :: enum {
	Right,
	Left,
}

// Get a zipper out of a tree, the focus is on the root node.
zip_from_tree :: proc(t: Tree) -> Zipper {
	return Zipper{t, nil}
}

// Get the tree out of the zipper.
zip_to_tree :: proc(z: Zipper) -> Tree {
	z := z

	for z.trail != nil {
		z = zip_up(z)
	}

	return z.tree
}

// Get the value of the focus node.
zip_value :: proc(z: Zipper) -> int {
	return z.tree.value
}

// Move the focus to the left child of the focus node, returns a new zipper.
// If there is no left child, return a zero value Zipper.
zip_left :: proc(z: Zipper) -> Zipper {
	if z.tree.left == nil {
		return Zipper{}
	}

	step := new_clone(Step{.Left, z.tree.value, z.tree.right, z.trail})

	return Zipper{z.tree.left, step}
}

// Move the focus to the right child of the focus node, returns a new zipper.
// If there is no right child, return a zero value Zipper.
zip_right :: proc(z: Zipper) -> Zipper {
	if z.tree.right == nil {
		return Zipper{}
	}

	step := new_clone(Step{.Right, z.tree.value, z.tree.left, z.trail})

	return Zipper{z.tree.right, step}
}

// Move the focus to the parent of the focus node, returns a new zipper.
// If there is no parent, return a zero value Zipper.
zip_up :: proc(z: Zipper) -> Zipper {
	if z.trail == nil {
		return Zipper{}
	}

	step := z.trail
	parent: ^Node

	if step.action == .Left {
		parent = new_clone(Node{step.value, z.tree, step.tree})
	} else {
		parent = new_clone(Node{step.value, step.tree, z.tree})
	}

	return Zipper{parent, step.next}
}

// Set the value of the focus node, returns a new zipper.
zip_set_value :: proc(z: Zipper, value: int) -> Zipper {
	node := new_clone(Node{value, z.tree.left, z.tree.right})

	return Zipper{node, z.trail}
}

// Set the left subtree of the focus node, returns a new zipper.
zip_set_left :: proc(z: Zipper, subtree: Tree) -> Zipper {
	node := new_clone(Node{z.tree.value, subtree, z.tree.right})

	return Zipper{node, z.trail}
}

// Set the right subtree of the focus node, returns a new zipper.
zip_set_right :: proc(z: Zipper, subtree: Tree) -> Zipper {
	node := new_clone(Node{z.tree.value, z.tree.left, subtree})

	return Zipper{node, z.trail}
}
