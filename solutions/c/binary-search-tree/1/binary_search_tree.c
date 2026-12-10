#include "binary_search_tree.h"
#include <stdlib.h>

// assume all params to static methods are valid, as they're only called
// internally and preconditions are checked before calling.

static size_t tree_size(node_t *tree) {
  return tree ? 1 + tree_size(tree->left) + tree_size(tree->right) : 0;
}

static void walk_tree(node_t *tree, int *data, size_t *index) {
  if (!tree) {
    return;
  }

  walk_tree(tree->left, data, index);
  data[(*index)++] = tree->data;
  walk_tree(tree->right, data, index);
}

static node_t *insert_data(node_t *tree, int data) {
  if (tree->data >= data) {
    if (tree->left) {
      tree->left = insert_data(tree->left, data);
    } else {
      node_t *new_node = calloc(1, sizeof(*new_node));

      if (!new_node) {
        return NULL;
      }

      new_node->data = data;
      tree->left = new_node;
    }
  } else {
    if (tree->right) {
      tree->right = insert_data(tree->right, data);
    } else {
      node_t *new_node = calloc(1, sizeof(*new_node));

      if (!new_node) {
        return NULL;
      }

      new_node->data = data;
      tree->right = new_node;
    }
  }

  return tree;
}

node_t *build_tree(int *tree_data, size_t tree_data_len) {
  if (!tree_data || tree_data_len == 0) {
    return NULL;
  }

  node_t *tree = calloc(1, sizeof(*tree));

  if (!tree) {
    return NULL;
  }

  for (size_t i = 0; i < tree_data_len; i++) {
    if (i == 0) {
      tree->data = tree_data[i];
    } else {
      tree = insert_data(tree, tree_data[i]);
    }
  }

  return tree;
}

void free_tree(node_t *tree) {
  if (tree) {
    free_tree(tree->left);
    free_tree(tree->right);
  }
  free(tree);
}

int *sorted_data(node_t *tree) {
  if (!tree) {
    return NULL;
  }

  size_t count = tree_size(tree);
  int *data = calloc(count, sizeof(*data));

  if (!data) {
    return NULL;
  }

  size_t index = 0;

  walk_tree(tree, data, &index);

  return data;
}
