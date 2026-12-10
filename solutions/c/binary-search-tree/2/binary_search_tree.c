#include "binary_search_tree.h"

#include <stdbool.h>
#include <stdlib.h>

static size_t tree_size(const node_t *tree) {
  return tree ? 1 + tree_size(tree->left) + tree_size(tree->right) : 0;
}

static void fill_in_order(node_t *tree, int *data, size_t *index) {
  if (!tree) {
    return;
  }

  fill_in_order(tree->left, data, index);
  data[(*index)++] = tree->data;
  fill_in_order(tree->right, data, index);
}

static bool insert(node_t **link, int data) {
  while (*link) {
    link = data <= (*link)->data ? &(*link)->left : &(*link)->right;
  }

  *link = calloc(1, sizeof(**link));

  if (!*link) {
    return false;
  }

  (*link)->data = data;
  return true;
}

node_t *build_tree(int *tree_data, size_t tree_data_len) {
  if (!tree_data) {
    return NULL;
  }

  node_t *tree = NULL;

  for (size_t i = 0; i < tree_data_len; i++) {
    if (!insert(&tree, tree_data[i])) {
      free_tree(tree);
      return NULL;
    }
  }

  return tree;
}

void free_tree(node_t *tree) {
  if (tree) {
    free_tree(tree->left);
    free_tree(tree->right);
    free(tree);
  }
}

int *sorted_data(node_t *tree) {
  if (!tree) {
    return NULL;
  }

  int *data = malloc(tree_size(tree) * sizeof(*data));

  if (!data) {
    return NULL;
  }

  size_t index = 0;

  fill_in_order(tree, data, &index);

  return data;
}
