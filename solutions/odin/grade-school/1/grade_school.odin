package grade_school

import "core:slice"

School :: struct {
	grades:       map[u8][dynamic]string,
	all_students: map[string]struct{},
}

Grade :: struct {
	id:       u8,
	students: []string,
}

add :: proc(self: ^School, student: string, grade: u8) -> bool {
	if student in self.all_students {
		return false
	}

	if grade not_in self.grades {
		self.grades[grade] = {}
	}

	list := &self.grades[grade]
	position, found := slice.binary_search(list[:], student)
	assert(!found)

	inject_at(list, position, student)
	self.all_students[student] = {}

	return true
}

grade :: proc(self: ^School, id: u8) -> []string {
	return self.grades[id][:]
}

roster :: proc(self: ^School) -> []Grade {
	grades := make([]Grade, len(self.grades))

	idx := 0
	for grade, students in self.grades {
		grades[idx] = Grade {
			id       = grade,
			students = students[:],
		}
		idx += 1
	}

	slice.sort_by(grades, grade_order)

	return grades
}

delete_school :: proc(self: ^School) {
	for _, students in self.grades {
		delete(students)
	}
	delete(self.grades)
	delete(self.all_students)
}

@(private = "file")
grade_order :: proc(lhs, rhs: Grade) -> bool {
	return lhs.id < rhs.id
}
