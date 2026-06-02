#include <stdio.h>
#include <stdlib.h>


// dynamic arrays

typedef struct darray {
	int *arr;
	int len;
	int capacity;
} darray;

darray new_darray(void) {
	int *arr = malloc(8*sizeof(int));
	darray da = {arr, 0, 8};
	return da;
}

void free_darray(darray *da) {
	free(da->arr);
}

darray make_darray(int arr[], int len) {
	darray da = {arr, len, len};
	return da;
}

void darray_show(darray da) {
	printf("[ ");
	for (int i = 0; i < da.len; i++)
		printf("%d ", da.arr[i]);
	printf("] (%d of %d)\n", da.len, da.capacity);
}

void darray_expand(darray *da) {
	int new_cap = 2 * da->capacity;
	if (new_cap == 0)
		new_cap = 1;
	int *new_arr = malloc(new_cap * sizeof(int));
	for (int i = 0; i < da->len; i++)
		new_arr[i] = da->arr[i];
	free(da->arr);
	da->arr = new_arr;
	da->capacity = new_cap;
}

void darray_push(darray *da, int x) {
	if (da->len == da->capacity)
		darray_expand(da);
	da->arr[da->len++] = x;
}

int darray_pop(darray *da) {
	if (da->len == 0) {
		fprintf(stderr, "array underflow\n");
		exit(1);
	}
	return da->arr[--da->len];
}

void test_darray(void) {
	darray da = new_darray();
	for (int i = 0; i < 10; i++) {
		darray_show(da);
		darray_push(&da, i);
	}
	for (int i = 0; i < 10; i++) {
		darray_show(da);
		darray_pop(&da);
	}
	darray_show(da);
	free_darray(&da);
}


// binary search trees

// the bstree struct stores a node of the tree
// an entire tree is **bstree, pointing to an allocated space that holds
// a pointer to the tree's root, or NULL if the tree is empty
// this way we can switch a tree between being empty or nonempty
typedef struct bstree {
	struct bstree *parent;
	int key;
	struct bstree *left;
	struct bstree *right;
} bstree;

void bst_node_show(bstree *node) {
	if (!node) {
		printf("#");
		return;
	}
	printf("( %d ", node->key);
	bst_node_show(node->left);
	printf(" ");
	bst_node_show(node->right);
	printf(" )");
}

void bst_show(bstree **bst) {
	bst_node_show(*bst);
	printf("\n");
}

bstree **new_bstree(void) {
	bstree **bst = malloc(sizeof(bstree *));
	*bst = NULL;
	return bst;
}

void free_bst_node(bstree *node) {
	if (node->left)
		free_bst_node(node->left);
	if (node->right)
		free_bst_node(node->right);
	free(node);
}

void free_bstree(bstree **bst) {
	free_bst_node(*bst);
	free(bst);
}

void bst_insert(bstree **bst, int key) {
	bstree *parent = NULL;
	bstree *x = *bst;
	while (x) {
		parent = x;
		if (key < x->key) {
			x = x->left;
		} else {
			x = x->right;
		}
	}
	bstree *node = malloc(sizeof(bstree));
	node->parent = parent;
	node->key = key;
	node->left = node->right = NULL;
	if (!parent) {
		*bst = node;
	} else if (key < parent->key) {
		parent->left = node;
	} else {
		parent->right = node;
	}
}

bstree *bst_search(bstree *x, int key) {
	while (x && x->key != key) {
		if (key < x->key) {
			x = x->left;
		} else {
			x = x->right;
		}
	}
	return x;
}

bstree *bst_min(bstree *x) {
	while (x->left) {
		x = x->left;
	}
	return x;
}

bstree *bst_max(bstree *x) {
	while (x) {
		x = x->right;
	}
	return x;
}

bstree *bst_successor(bstree *x) {
	if (x->right) {
		return bst_min(x->right);
	}
	while (x->parent && x == x->parent->right)
		x = x->parent;
	return x->parent;
}

void bst_transplant(bstree **bst, bstree *u, bstree *v) {
	// puts v in u's place
	// modifies v's parent and u's parent's children
	if (!u->parent) {
		*bst = v;
	} else if (u->parent->left == u) {
		u->parent->left = v;
	} else {
		u->parent->right = v;
	}
	if (v)
		v->parent = u->parent;
}

void bst_delete(bstree **bst, bstree *z) {
	if (!z->left) {
		bst_transplant(bst, z, z->right);
	} else if (!z->right) {
		bst_transplant(bst, z, z->left);
	} else {
		// y = successor(z), we know y->left == NULL
		bstree *y = bst_min(z->right);
		if (y != z->right) {
			bst_transplant(bst, y, y->right);
			y->right = z->right;
			y->right->parent = y;
		}
		bst_transplant(bst, z, y);
		y->left = z->left;
		y->left->parent = y;
	}
	z->parent = z->left = z->right = NULL; // don't want to free those
	free_bst_node(z);
}

void test_bstree(void) {
	int adds[10] = {12, 5, 18, 2, 9, 15, 20, 19, 17, 13};
	/* int adds[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9}; */
	/* int adds[10] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}; */
	bstree **bst = new_bstree();
	for (int i = 0; i < 10; i++) {
		bst_show(bst);
		bst_insert(bst, adds[i]);
	}
	bst_show(bst);
	/* bstree *x = bst_search(*bst, 2); */
	/*
	while (x) {
		bst_node_show(x);
		printf("\n");
		x = bst_successor(x);
	}
	*/
	bst_delete(bst, bst_search(*bst, 18));
	bst_show(bst);
	free_bstree(bst);
}


// red-black trees

typedef enum rbt_color {
	RED, BLACK
} rbt_color;

typedef struct rbtree {
	struct rbtree *parent;
	int key;
	rbt_color color;
	struct rbtree *left;
	struct rbtree *right;
} rbtree;

// <basically duplicate code>

void rbt_node_show(rbtree *node) {
	if (!node) {
		printf("#");
		return;
	}
	char col = (node->color == RED) ? 'r' : 'b';
	printf("(%c %d ", col, node->key);
	rbt_node_show(node->left);
	printf(" ");
	rbt_node_show(node->right);
	printf(" )");
}

void rbt_show(rbtree **rbt) {
	rbt_node_show(*rbt);
	printf("\n");
}

rbtree **new_rbtree(void) {
	rbtree **rbt = malloc(sizeof(rbtree *));
	*rbt = NULL;
	return rbt;
}

void free_rbt_node(rbtree *node) {
	if (node->left)
		free_rbt_node(node->left);
	if (node->right)
		free_rbt_node(node->right);
	free(node);
}

void free_rbtree(rbtree **rbt) {
	free_rbt_node(*rbt);
	free(rbt);
}

rbtree *rbt_search(rbtree *x, int key) {
	while (x && x->key != key) {
		if (key < x->key) {
			x = x->left;
		} else {
			x = x->right;
		}
	}
	return x;
}

rbtree *rbt_min(rbtree *x) {
	while (x->left) {
		x = x->left;
	}
	return x;
}

rbtree *rbt_max(rbtree *x) {
	while (x) {
		x = x->right;
	}
	return x;
}

// </basically duplicate code>

void rbt_left_rotate(rbtree **rbt, rbtree *x) {
	rbtree *y = x->right;
	x->right = y->left;
	if (y->left)
		y->left->parent = x;
	y->parent = x->parent;
	if (!x->parent) {
		*rbt = y;
	} else if (x == x->parent->left) {
		x->parent->left = y;
	} else {
		x->parent->right = y;
	}
	y->left = x;
	x->parent = y;
}

void rbt_right_rotate(rbtree **rbt, rbtree *y) {
	rbtree *x = y->left;
	y->left = x->right;
	if (x->right)
		x->right->parent = y;
	x->parent = y->parent;
	if (!y->parent) {
		*rbt = x;
	} else if (y == y->parent->left) {
		y->parent->left = x;
	} else {
		y->parent->right = x;
	}
	x->right = y;
	y->parent = x;
}

void rbt_insert_fixup(rbtree **rbt, rbtree *node) {
	while (node->parent && node->parent->color == RED) {
		if (node->parent == node->parent->parent->left) {
			rbtree *unc = node->parent->parent->right;
			if (unc && unc->color == RED) {
				node->parent->color = BLACK;
				unc->color = BLACK;
				node->parent->parent->color = RED;
				node = node->parent->parent;
			} else {
				if (node == node->parent->right) {
					node = node->parent;
					rbt_left_rotate(rbt, node);
				}
				node->parent->color = BLACK;
				node->parent->parent->color = RED;
				rbt_right_rotate(rbt, node->parent->parent);
			}
		} else {
			rbtree *unc = node->parent->parent->left;
			if (unc && unc->color == RED) {
				node->parent->color = BLACK;
				unc->color = BLACK;
				node->parent->parent->color = RED;
				node = node->parent->parent;
			} else {
				if (node == node->parent->left) {
					node = node->parent;
					rbt_right_rotate(rbt, node);
				}
				node->parent->color = BLACK;
				node->parent->parent->color = RED;
				rbt_left_rotate(rbt, node->parent->parent);
			}
		}
	}
	(*rbt)->color = BLACK;
}

void rbt_insert(rbtree **rbt, int key) {
	rbtree *parent = NULL;
	rbtree *x = *rbt;
	while (x) {
		parent = x;
		if (key < x->key) {
			x = x->left;
		} else {
			x = x->right;
		}
	}
	rbtree *node = malloc(sizeof(rbtree));
	node->parent = parent;
	node->key = key;
	node->left = node->right = NULL;
	node->color = RED;
	if (!parent) {
		*rbt = node;
	} else if (key < parent->key) {
		parent->left = node;
	} else {
		parent->right = node;
	}
	rbt_insert_fixup(rbt, node);
}

void rbt_transplant(rbtree **rbt, rbtree *u, rbtree *v) {
	// puts v in u's place
	// modifies v's parent and u's parent's children
	if (!u->parent) {
		*rbt = v;
	} else if (u->parent->left == u) {
		u->parent->left = v;
	} else {
		u->parent->right = v;
	}
	if (v)
		v->parent = u->parent;
}

void rbt_delete_fixup(rbtree **rbt, rbtree *x, rbtree *xp) {
	while (x != *rbt && (!x || x->color == BLACK)) {
		if (x == xp->left) {
			// sibling is never NULL because x is double-black
			rbtree *sibling = xp->right;
			if (sibling->color == RED) {
				sibling->color = BLACK;
				xp->color = RED;
				rbt_left_rotate(rbt, xp);
				sibling = xp->right;
			}
			if ((!sibling->left || sibling->left->color == BLACK)
			    && (!sibling->right
				|| sibling->right->color == BLACK)) {
				sibling->color = RED;
				x = xp;
				xp = xp->parent;
			} else {
				if (!sibling->right
				    || sibling->right->color == BLACK) {
					if (sibling->left)
						sibling->left->color = BLACK;
					sibling->color = RED;
					rbt_right_rotate(rbt, sibling);
					sibling = xp->right;
				}
				sibling->color = xp->color;
				xp->color = BLACK;
				if (sibling->right)
					sibling->right->color = BLACK;
				rbt_left_rotate(rbt, xp);
				x = *rbt;
				break;  // redundant
			}
		} else {
			// sibling is never NULL because x is double-black
			rbtree *sibling = xp->left;
			if (sibling->color == RED) {
				sibling->color = BLACK;
				xp->color = RED;
				rbt_right_rotate(rbt, xp);
				sibling = xp->left;
			}
			if ((!sibling->right || sibling->right->color == BLACK)
			    && (!sibling->right
				|| sibling->left->color == BLACK)) {
				sibling->color = RED;
				x = xp;
				xp = xp->parent;
			} else {
				if (!sibling->left
				    || sibling->left->color == BLACK) {
					if (sibling->right)
						sibling->right->color = BLACK;
					sibling->color = RED;
					rbt_left_rotate(rbt, sibling);
					sibling = xp->left;
				}
				sibling->color = xp->color;
				xp->color = BLACK;
				if (sibling->left)
					sibling->left->color = BLACK;
				rbt_right_rotate(rbt, xp);
				x = *rbt;
				break;  // redundant
			}
		}
	}
	if (x)
		x->color = BLACK;
}

void rbt_delete(rbtree **rbt, rbtree *z) {
	// either y=z, z has only one child, x is that child
	// or y is z's successor and x is y's only (right) child
	rbtree *x;
	rbtree *xp = z->parent;
	rbt_color y_orig_color = z->color;
	if (!z->left) {
		x = z->right;
		rbt_transplant(rbt, z, z->right);
	} else if (!z->right) {
		x = z->left;
		rbt_transplant(rbt, z, z->left);
	} else {
		// y = successor(z), we know y->left == NULL
		rbtree *y = rbt_min(z->right);
		y_orig_color = y->color;
		x = y->right;
		if (y != z->right) {
			rbt_transplant(rbt, y, y->right);
			y->right = z->right;
			y->right->parent = y;
			xp = y->parent;
		} else {
			xp = y;
		}
		rbt_transplant(rbt, z, y);
		y->left = z->left;
		y->left->parent = y;
		y->color = z->color;
	}
	if (y_orig_color == BLACK)
		rbt_delete_fixup(rbt, x, xp);
	z->parent = z->left = z->right = NULL; // don't want to free those
	free_rbt_node(z);
}

void test_rbtree(void) {
	/* int adds[10] = {12, 5, 18, 2, 9, 15, 20, 19, 17, 13}; */
	/* int adds[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}; */
	/* int adds[10] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}; */
	int adds[6] = {41, 38, 31, 12, 19, 8};
	rbtree **rbt = new_rbtree();
	for (int i = 0; i < 6; i++) {
		rbt_show(rbt);
		rbt_insert(rbt, adds[i]);
	}
	int dels[6] = {8, 12, 19, 31, 38, 41};
	for (int i = 0; i < 6; i++) {
		rbt_show(rbt);
		rbtree *z = rbt_search(*rbt, dels[i]);
		/* rbt_node_show(z); */
		/* printf("\n"); */
		rbt_delete(rbt, z);
	}
	rbt_show(rbt);
	/* free_rbtree(rbt); */
}

int main(void) {
	test_rbtree();
}
