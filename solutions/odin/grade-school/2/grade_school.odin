package grade_school

import "core:slice"
import "core:strings"

School :: struct {
	grades:       map[u8][dynamic]string,
	all_students: map[string]struct{},
}

Grade :: struct {
	id:       u8,
	students: []string,
}

add :: proc(self: ^School, student: string, id: u8) -> bool {
	if student in self.all_students {
		return false
	}

	_, list, _, _ := map_entry(&self.grades, id)

	position, _ := slice.binary_search(list[:], student)

	name := strings.clone(student)
	inject_at(list, position, name)
	self.all_students[name] = {}

	return true
}

grade :: proc(self: ^School, id: u8) -> []string {
	return self.grades[id][:]
}

roster :: proc(self: ^School) -> []Grade {
	grades := make([]Grade, len(self.grades))

	idx := 0
	for id, students in self.grades {
		grades[idx] = Grade{id, students[:]}
		idx += 1
	}

	slice.sort_by(grades, proc(a, b: Grade) -> bool {
		return a.id < b.id
	})

	return grades
}

delete_school :: proc(self: ^School) {
	for _, students in self.grades {
		delete(students)
	}

	delete(self.grades)

	// since both the name in all_students and in the grade list are
	// the same clone, only delete once, to avoid double free.
	for student in self.all_students {
		delete(student)
	}

	delete(self.all_students)
}
