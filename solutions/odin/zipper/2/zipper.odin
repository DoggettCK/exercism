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
	return {tree = t}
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
		return {}
	}

	step := new_clone(
		Step{action = .Left, value = z.tree.value, tree = z.tree.right, next = z.trail},
	)

	return {tree = z.tree.left, trail = step}
}

// Move the focus to the right child of the focus node, returns a new zipper.
// If there is no right child, return a zero value Zipper.
zip_right :: proc(z: Zipper) -> Zipper {
	if z.tree.right == nil {
		return {}
	}

	step := new_clone(
		Step{action = .Right, value = z.tree.value, tree = z.tree.left, next = z.trail},
	)

	return {tree = z.tree.right, trail = step}
}

// Move the focus to the parent of the focus node, returns a new zipper.
// If there is no parent, return a zero value Zipper.
zip_up :: proc(z: Zipper) -> Zipper {
	if z.trail == nil {
		return {}
	}

	step := z.trail
	left, right := z.tree, step.tree

	if step.action == .Right {
		left, right = right, left
	}

	parent := new_clone(Node{value = step.value, left = left, right = right})

	return {tree = parent, trail = step.next}
}

// Set the value of the focus node, returns a new zipper.
zip_set_value :: proc(z: Zipper, value: int) -> Zipper {
	node := z.tree^
	node.value = value

	return {tree = new_clone(node), trail = z.trail}
}

// Set the left subtree of the focus node, returns a new zipper.
zip_set_left :: proc(z: Zipper, subtree: Tree) -> Zipper {
	node := z.tree^
	node.left = subtree

	return {tree = new_clone(node), trail = z.trail}
}

// Set the right subtree of the focus node, returns a new zipper.
zip_set_right :: proc(z: Zipper, subtree: Tree) -> Zipper {
	node := z.tree^
	node.right = subtree

	return {tree = new_clone(node), trail = z.trail}
}
