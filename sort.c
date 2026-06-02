#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEN 10
int arr[LEN] = {7, 2, 1, 3, 9, 6, 4, 0, 5, 8};


int is_sorted(int arr[], int len) {
	for (int i = 0; i+1 < len; i++) {
		if (arr[i] > arr[i+1])
			return 0;
	}
	return 1;
}

void show_arr(int arr[], int len) {
	printf("[ ");
	for (int i = 0; i < len; i++)
		printf("%d ", arr[i]);
	if (is_sorted(arr, len)) {
		printf("] (sorted)\n");
	} else {
		printf("] (unsorted)\n");
	}
}

void insertion_sort(int arr[], int len) {
	for (int i = 1; i < len; i++) {
		for (int j = i-1; j >= 0; j--) {
			if (arr[j] <= arr[j+1])
				break;
			int temp = arr[j];
			arr[j] = arr[j+1];
			arr[j+1] = temp;
		}
	}
}

void merge(int arr[], int p, int q, int r) {
	int *left = (int *) malloc((q - p) * sizeof(int));
	int *right = (int *) malloc((r - q) * sizeof(int));
	for (int i = 0; i < q-p; i++)
		left[i] = arr[p+i];
	for (int i = 0; i < r-q; i++) {
		right[i] = arr[q+i];
	}
	int i = 0;
	int j = 0;
	while (i < (q - p) && j < (r - q)) {
		if (left[i] <= right[j]) {
			arr[p+i+j] = left[i];
			i++;
		} else {
			arr[p+i+j] = right[j];
			j++;
		}
	}
	while (i < (q - p)) {
		arr[p+i+j] = left[i];
		i++;
	}
	while (j < (r - q)) {
		arr[p+i+j] = right[j];
		j++;
	}
	free(left);
	free(right);
}

void merge_sort(int arr[], int start, int end) {
	if (end - start <= 1)
		return;
	int mid = (start + end) / 2;
	merge_sort(arr, start, mid);
	merge_sort(arr, mid, end);
	merge(arr, start, mid, end);
}

struct max_heap {
	int *arr;
	int len;
	int capacity;
};

struct max_heap new_max_heap(int capacity) {
	int *arr = malloc(capacity * sizeof(int));
	struct max_heap h = {arr, 0, capacity};
	return h; 
}

void free_max_heap(struct max_heap *h) {
	free(h->arr);
}

void max_heapify(struct max_heap *h, int i) {
	int k = i;
	if (2*i+1 < h->len && h->arr[2*i+1] > h->arr[k])
		k = 2*i+1;   // go left
	if (2*i+2 < h->len && h->arr[2*i+2] > h->arr[k])
		k = 2*i+2; // go right
	if (k != i) {
		int temp = h->arr[i];
		h->arr[i] = h->arr[k];
		h->arr[k] = temp;
		max_heapify(h, k);
	}
}

struct max_heap build_max_heap(int arr[], int len, int capacity) {
	struct max_heap h = {arr, len, capacity};
	for (int i = len/2; i >= 0; i--)
		max_heapify(&h, i);
	return h;
}

void max_heap_insert(struct max_heap *h, int k) {
	if (h->len >= h->capacity) {
		fprintf(stderr, "heap overflow\n");
		exit(1);
	}
	int i = h->len++;
	h->arr[i] = k;
	while (i > 0) {
		int p = (i-1)/2;
		if (h->arr[p] >= h->arr[i])
			break;
		int temp = h->arr[p];
		h->arr[p] = h->arr[i];
		h->arr[i] = temp;
		i = p;
	}
}

int max_heap_extract_max(struct max_heap *h) {
	if (h->len == 0) {
		fprintf(stderr, "heap underflow\n");
		exit(1);
	}
	int ret = h->arr[0];
	h->arr[0] = h->arr[--h->len];
	max_heapify(h, 0);
	return ret;
}

void test_max_heap() {
	struct max_heap h = new_max_heap(10);
	show_arr(h.arr, h.len);
	for (int i = 0; i < 10; i++) {
		printf("%d ", arr[i]);
		max_heap_insert(&h, arr[i]);
		show_arr(h.arr, h.len);
	}
	for (int i = 0; i < 10; i++) {
		int k = max_heap_extract_max(&h);
		printf("%d ", k);
		show_arr(h.arr, h.len);
	}
	free_max_heap(&h);
}

void heap_sort(int arr[], int len) {
	struct max_heap h = build_max_heap(arr, len, len);
	for (int i = len-1; i >= 1; i--) {
		int temp = arr[0];
		arr[0] = arr[i];
		arr[i] = temp;
		h.len--;
		max_heapify(&h, 0);
	}
}

int partition(int arr[], int start, int end) {
	// must have start < end
	int piv = arr[end - 1];
	int div = start;
	for (int i = start; i < end-1; i++) {
		if (arr[i] <= piv) {
			int temp = arr[div];
			arr[div] = arr[i];
			arr[i] = temp;
			div += 1;
		}
	}
	arr[end - 1] = arr[div];
	arr[div] = piv;
	return div;
}

void quick_sort(int arr[], int start, int end) {
	if (end - start <= 1)
		return;
	int mid = partition(arr, start, end);
	quick_sort(arr, start, mid);
	quick_sort(arr, mid+1, end);
}

int rand_partition(int arr[], int start, int end) {
	int i = start + rand() % (end - start);
	int temp = arr[i];
	arr[i] = arr[end-1];
	arr[end-1] = temp;
	partition(arr, start, end);
}

void rand_quick_sort(int arr[], int start, int end) {
	if (end - start <= 1)
		return;
	int mid = rand_partition(arr, start, end);
	rand_quick_sort(arr, start, mid);
	rand_quick_sort(arr, mid+1, end);
}

int main(void) {
	/* test_max_heap(); */
	/* srand(time(0)); */
	show_arr(arr, LEN);
	heap_sort(arr, LEN);
	show_arr(arr, LEN);
}
