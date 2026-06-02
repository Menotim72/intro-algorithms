#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

int cut_rod_aux(int n, int p[n], int vals[n+1]) {
	if (vals[n] >= 0)
		return vals[n];
	int max = INT_MIN;
	for (int i = 1; i < n+1; i++) {
		int val = p[i-1] + cut_rod_aux(n-i, p, vals);
		if (max < val)
			max = val;
	}
	vals[n] = max;
	return max;
}

int cut_rod(int n, int p[n]) {
	int *vals = malloc((n+1)*sizeof(int));
	vals[0] = 0;
	for (int i = 1; i < n+1; i++)
		vals[i] = INT_MIN;
	int val = cut_rod_aux(n, p, vals);
	free(vals);
	return val;
}

int *extended_bottom_up_cut_rod(int n, int p[n]) {
	int *vals = malloc((n+1)*sizeof(int));
	int *cuts = malloc(n * sizeof(int));
	vals[0] = 0;
	for (int i = 1; i < n+1; i++)
		vals[i] = INT_MIN;
	for (int m = 1; m < n; m++) {
		int max = INT_MIN;
		int maxi = -1;
		for (int i = 1; i < m+1; i++) {
			int val = p[i-1] + vals[m-i];
			if (max < val) {
				max = val;
				maxi = i;
			}
		}
		vals[m] = max;
		cuts[m-1] = maxi;
	}
	return cuts;
}

int *longest_common_subsequence(int *x, int lx, int *y, int ly) {
	// the LCS of x[:i] and y[:j] is subs[(lx+1)*j+i]
	int *subs = malloc((lx+1)*(ly+1)*sizeof(int));
	for (int i = 0; i < lx; i++)
		subs[i] = 0;
	for (int j = 1; j < ly; j++)
		subs[lx*j] = 0;
	for (int i = 0; i < lx; i++) {
		for (int j = 0; j < ly; j++) {
			if (x[i] == y[j]) {
				subs[(lx+1)*(j+1) + i+1] = subs[(lx+1)*j + i] + 1;
			} else if (subs[(lx+1)*j + i+1] > subs[(lx+1)*(j+1) + i]) {
				subs[(lx+1)*(j+1) + i+1] = subs[(lx+1)*j + i+1];
			} else {
				subs[(lx+1)*(j+1) + i+1] = subs[(lx+1)*(j+1) + i];
			}
		}
	}

	// builds the subsequence
	// returns an array where the first element is the LCS length
	// and the rest is the LCS
	int r = subs[(lx+1)*(ly+1)-1];
	int *lcs = malloc((r+1)*sizeof(int));
	lcs[0] = r;
	int i = lx-1;
	int j = ly-1;
	int k = r-1;
	while (k >= 0) {
		if (x[i] == y[j]) {
			lcs[k+1] = x[i];
			k--;
			i--;
			j--;
		} else if (subs[(lx+1)*j + i+1] > subs[(lx+1)*(j+1) + i]) {
			j--;
		} else {
			i--;
		}
	}
	free(subs);
	return lcs;
}

char *longest_common_substring(char *x, char *y) {
	int lx = strlen(x);
	int ly = strlen(y);
	int *ix = malloc(lx*sizeof(int));
	for (int i = 0; i < lx; i++)
		ix[i] = x[i];
	int *iy = malloc(ly*sizeof(int));
	for (int j = 0; j < ly; j++)
		iy[j] = y[j];
	int *lcs = longest_common_subsequence(ix, lx, iy, ly);
	free(ix);
	free(iy);
	char *lcss = malloc((lcs[0]+1)*sizeof(char));
	for (int k = 0; k < lcs[0]; k++)
		lcss[k] = lcs[k+1];
	lcss[lcs[0]] = '\0';
	return lcss;
}

int main(void) {
	/*
	int p[] = {1, 5, 8, 9, 10, 17, 17, 20, 24, 30};
	int *cuts = extended_bottom_up_cut_rod(10, p);
	for (int i = 0; i < 10; i++)
		printf("%d\n", cuts[i]);
	*/
	/*
	int x[8] = {1, 0, 0, 1, 0, 1, 0, 1};
	int y[9] = {0, 1, 0, 1, 1, 0, 1, 1, 0};
	int *lcs = longest_common_subsequence(x, 8, y, 9);
	for (int i = 0; i < *lcs; i++)
		printf("%d ", lcs[i+1]);
	printf("\n");
	*/
	char *s1 = "ACCGGTCGAGTGCGCGGAAGCCGGCCGAA";
	char *s2 = "GTCGTTCGGAATGCCGTTGCTCTGTAAA";
	printf("%s\n", longest_common_substring(s1, s2));
}
