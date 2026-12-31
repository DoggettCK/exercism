package relative_distance

Name :: string
Children :: []Name
FamilyTree :: map[Name]Children
Relatives :: [dynamic]Name
FamilyGraph :: map[Name]Relatives

degree_of_separation :: proc(family: FamilyTree, from: string, to: string) -> int {
	context.allocator = context.temp_allocator

	graph := build_graph(family)

	distance := make(map[Name]int)
	distance[from] = 0

	queue: [dynamic]Name
	append(&queue, from)

	for head := 0; head < len(queue); head += 1 {
		person := queue[head]

		if person == to {
			return distance[person]
		}

		for relative in graph[person] {
			if relative not_in distance {
				distance[relative] = distance[person] + 1
				append(&queue, relative)
			}
		}
	}

	return -1
}

@(private = "file")
build_graph :: proc(family: FamilyTree) -> (graph: FamilyGraph) {
	for parent, children in family {
		for child in children {
			add_relative(&graph, parent, child)
			add_relative(&graph, child, parent)

			for sibling in children {
				if sibling == child {
					continue
				}
				add_relative(&graph, child, sibling)
			}
		}
	}
	return
}

@(private = "file")
add_relative :: proc(graph: ^FamilyGraph, person, relative: Name) {
	_, relatives, _, _ := map_entry(graph, person)
	append(relatives, relative)
}
