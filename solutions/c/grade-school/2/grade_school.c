#include "grade_school.h"
#include <string.h>

static int compare_students(const student_t *a, const student_t *b) {
  if (a->grade != b->grade) {
    return a->grade < b->grade ? -1 : 1;
  }

  return strcmp(a->name, b->name);
}

void init_roster(roster_t *roster) {
  if (roster) {
    roster->count = 0;
  }
}

bool add_student(roster_t *roster, const char *name, uint8_t grade) {
  if (!roster || !name || roster->count >= MAX_STUDENTS) {
    return false;
  }

  size_t len = strlen(name);
  if (len >= MAX_NAME_LENGTH) {
    return false;
  }

  // A student can only be enrolled once, in any grade.
  for (size_t i = 0; i < roster->count; ++i) {
    if (strcmp(roster->students[i].name, name) == 0) {
      return false;
    }
  }

  student_t new_student = {.grade = grade};
  memcpy(new_student.name, name, len + 1);

  size_t pos = 0;
  while (pos < roster->count &&
         compare_students(&roster->students[pos], &new_student) < 0) {
    ++pos;
  }

  memmove(&roster->students[pos + 1], &roster->students[pos],
          (roster->count - pos) * sizeof(roster->students[0]));
  roster->students[pos] = new_student;
  roster->count++;

  return true;
}

roster_t get_grade(const roster_t *roster, uint8_t grade) {
  roster_t result = {0};

  if (!roster) {
    return result;
  }

  for (size_t i = 0; i < roster->count; ++i) {
    if (roster->students[i].grade == grade) {
      result.students[result.count++] = roster->students[i];
    }
  }

  return result;
}
