package relative_distance

Name :: string
Children :: []Name
FamilyTree :: map[Name]Children
Relatives :: [dynamic]Name
FamilyGraph :: map[Name]Relatives

degree_of_separation :: proc(family: FamilyTree, from: string, to: string) -> int {
	context.allocator = context.temp_allocator

	graph := make(FamilyGraph)

	for parent, children in family {
		for child in children {
			_, parent_relations, _, _ := map_entry(&graph, parent)

			append(parent_relations, child)

			_, child_relations, _, _ := map_entry(&graph, child)

			append(child_relations, parent)

			for other in children {
				if other == child {
					continue
				}

				append(child_relations, other)
			}
		}
	}

	distance := make(map[string]int)
	defer delete(distance)

	distance[from] = 0

	queue: [dynamic]string
	defer delete(queue)

	append(&queue, from)
	head := 0

	for head < len(queue) {
		person := queue[head]
		head += 1

		if person == to {
			return distance[person]
		}

		for neighbor in graph[person] {
			if neighbor not_in distance {
				distance[neighbor] = distance[person] + 1
				append(&queue, neighbor)
			}
		}
	}

	return -1
}
