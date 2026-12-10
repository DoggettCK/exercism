#include "grade_school.h"
#include <stdio.h>
#include <string.h>

void init_roster(roster_t *roster) {
  if (!roster) {
    return;
  }

  roster->count = 0;
}

bool add_student(roster_t *roster, const char *name, uint8_t grade) {
  if (!roster || !name || roster->count >= MAX_STUDENTS) {
    return false;
  }

  for (size_t i = 0; i < roster->count; ++i) {
    // Can't add 2 students with same name
    if (strncmp(roster->students[i].name, name, MAX_NAME_LENGTH) == 0) {
      return false;
    }
  }

  student_t new_student = {.grade = grade};

  snprintf(new_student.name, MAX_NAME_LENGTH, "%s", name);

  roster->students[roster->count++] = new_student;

  // Insert in sorted position
  if (roster->count > 1) {
    // Find the position to insert the new student
    size_t i = 0;
    for (; i < roster->count - 1; ++i) {
      if (roster->students[i].grade > new_student.grade ||
          (roster->students[i].grade == new_student.grade &&
           strncmp(roster->students[i].name, new_student.name,
                   MAX_NAME_LENGTH) > 0)) {
        break;
      }
    }

    // If it's not the last position, shift the students to make room for the
    // new student
    if (i < roster->count - 1) {
      memmove(&roster->students[i + 1], &roster->students[i],
              (roster->count - i - 1) * sizeof(student_t));
      roster->students[i] = new_student;
    }
  }
  return true;
}

roster_t get_grade(const roster_t *roster, uint8_t grade) {
  if (!roster || roster->count == 0 || grade > 12) {
    roster_t empty_roster = {0};
    return empty_roster;
  }

  roster_t grade_roster = {0};

  for (size_t i = 0; i < roster->count; ++i) {
    if (roster->students[i].grade == grade) {
      grade_roster.students[grade_roster.count++] = roster->students[i];
    }
  }

  return grade_roster;
}
