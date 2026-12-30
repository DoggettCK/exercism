package binary_search_tree

Tree :: ^Node

Node :: struct {
	value: int,
	left:  Tree,
	right: Tree,
}

destroy_tree :: proc(t: Tree) {
	if t == nil {
		return
	}

	if t.left != nil {
		destroy_tree(t.left)
	}
	if t.right != nil {
		destroy_tree(t.right)
	}

	free(t)
}

insert :: proc(t: ^Tree, value: int) {
	if t^ == nil {
		node := new(Node)
		node.value = value
		t^ = node

		return
	}

	if value <= t^.value {
		insert(&t^.left, value)
	} else {
		insert(&t^.right, value)
	}


}

sorted_data :: proc(t: Tree) -> []int {
	out := make([]int, tree_size(t))

	idx := 0

	fill_in_order(t, &out, &idx)

	return out
}

@(private = "file")
tree_size :: proc(t: Tree) -> int {
	if t == nil {
		return 0
	}

	return 1 + tree_size(t.left) + tree_size(t.right)
}

@(private = "file")
fill_in_order :: proc(t: Tree, arr: ^[]int, idx: ^int) {
	if t == nil {
		return
	}

	fill_in_order(t.left, arr, idx)
	arr[idx^] = t.value
	idx^ += 1
	fill_in_order(t.right, arr, idx)
}
