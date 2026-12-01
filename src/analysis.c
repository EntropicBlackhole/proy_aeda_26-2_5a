#include "../include/analysis.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

double prim(Data *data, HistoryNode *root, int animateAll) {

	// clock
	clock_t start = clock();

	Island *reached[data->i];

	// start at any node
	int steps = 0;

	reached[0] = &data->islands[0];
	int connected = 1;
  int c = 0;

	HistoryNode *tail = root;
	HistoryNode *current;

	while (connected < data->i) {

		Island *reaches;
		Bridge *best;
		float minimal_cost = -1;

		// find cheapest available edge
		for (int l = 0; l < connected; l++) for (int i = 0; i < data->b; i++) {

			if (data->bridges[i].banned) continue;


			if (data->bridges[i].orig == reached[l] || data->bridges[i].dest == reached[l]) {

				int is_loop = 0;
				for (int r = 0; r < connected; r++) {
					if (((data->bridges[i].orig == reached[l]) ? data->bridges[i].dest : data->bridges[i].orig) == reached[r]) {
						is_loop = 1;
						break;
					}
				}

				if (is_loop) continue;

				if (animateAll) {
					current = malloc(sizeof(HistoryNode));
					current->before = tail;
					current->after = NULL;
					current->current = data->bridges[i];
					current->status = 3;
					current->comparisons = ++c;
					
					tail->after = current;
					tail = current;
				}
				steps++;
        float length = data->bridges[i].length * (data->bridges[i].orig->terrain_cost + data->bridges[i].dest->terrain_cost)/2.0f;
				if (minimal_cost == -1 || minimal_cost > length) {
					minimal_cost = length;

					best = &data->bridges[i];
					reaches = (data->bridges[i].orig == reached[l]) ? data->bridges[i].dest : data->bridges[i].orig;
				}
				
				continue;
			}
		}

		// add bridge to set
		reached[connected] = reaches;

		current = malloc(sizeof(HistoryNode));
		current->before = tail;
		current->after = NULL;
		current->current = *best;
		current->status = 1;
    current->comparisons = tail->comparisons;
		steps++;

		tail->after = current;
		tail = current;

		connected++;
	}

	clock_t end = clock();
	double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    
  printf("prim se demoro %f segundos de tiempo de cpu con %d vertices\n", time_taken, data->i);

	return time_taken;
}

double kruskal(Data* data, HistoryNode* root, int animateAll) {
	// clock
  clock_t start = clock();
  int n = data->i;
  int e = data->b;
  int c = 0;
	Bridge* sortedEdges[e];
	// Bridge* output;
	int parent[n];
	Island* nodeList[n];
	int out = 0;

	int active = 0;
	for (int i = 0; i < e; i++) {
		if (!data->bridges[i].banned) sortedEdges[active++] = &(data->bridges[i]);
	}
	e = active;
	if (e == 0) return 0;

	for (int i = 0; i < n; i++) {
		parent[i] = i;
		nodeList[i] = &(data->islands[i]);
	}

	int notSorted = 1;
	// HistoryNode before = root;
	HistoryNode* tail = root;
	HistoryNode* current;
	// current.before = &root;
	// current.after = NULL;
	// current.before = &before;

	// animar esto talvez?
	while (notSorted) {
		notSorted = 0;

		for (int i = 0; i < e; i++) {
			if ((i + 1 != e) &&
				(sortedEdges[i]->length*(sortedEdges[i]->orig->terrain_cost+sortedEdges[i]->dest->terrain_cost)/2.0f > sortedEdges[i + 1]->length*(sortedEdges[i+1]->orig->terrain_cost+sortedEdges[i+1]->dest->terrain_cost)/2.0f)) {
				notSorted = 1;
				Bridge* temp = sortedEdges[i];
				sortedEdges[i] = sortedEdges[i + 1];
				sortedEdges[i + 1] = temp;
			}
		}
	}

	for (int i = 0; i < e; i++) {
		// get index of origin node
		int originIdx;
		int destIdx;
		int idx;

		// 0 is rejected
		// 1 is accepted
		// 3 is reviewing (current bridge)
		// 4 is traversing (tracing parents of current bridge)
		if (animateAll) {
			current = malloc(sizeof(HistoryNode));
		current->before = tail;
		current->after = NULL;
		current->current = *sortedEdges[i];
		current->status = 3;
    current->comparisons = tail->comparisons;
		tail->after = current;
		tail = current;
		}

		for (int j = 0; j < n; j++)
			if (nodeList[j] == sortedEdges[i]->orig) {
				originIdx = j;
				break;
			}
		for (int j = 0; j < n; j++)
			if (nodeList[j] == sortedEdges[i]->dest) {
				destIdx = j;
				break;
			}

		// se podria juntar ambos fors con if para ver cual de los dos subbucles ha terminado
		for (;;) {
			idx = parent[originIdx];
			if (idx == originIdx) break;
			if (animateAll) {
			current = malloc(sizeof(HistoryNode));
			current->before = tail;
			current->after = NULL;
			current->current =
				(Bridge){.orig = nodeList[idx], .dest = nodeList[originIdx]};
			current->status = 4;
      current->comparisons = ++c;
			tail->after = current;
			tail = current;
			}

			originIdx = idx;
		}
		for (;;) {
			idx = parent[destIdx];
			if (idx == destIdx) break;

			if (animateAll) {

			current = malloc(sizeof(HistoryNode));
			current->before = tail;
			current->after = NULL;
			current->current = // si se q estoy creando un nuevo puente pero no voy agregar un for loop aca dentro solo para buscar un puntero
				(Bridge){.orig = nodeList[idx], .dest = nodeList[destIdx]};
			current->status = 4;
      current->comparisons = ++c;
			tail->after = current;
			tail = current;
			}
			destIdx = idx;
		}
		
		if (originIdx == destIdx) {
			if (animateAll) {

			current = malloc(sizeof(HistoryNode));
			current->before = tail;
			current->after = NULL;
			current->current = *sortedEdges[i];
			current->status = 0;
      current->comparisons = ++c;
			tail->after = current;
			tail = current;
			}

			continue;
		}

		// tenemos que despintar todos los puntos de historia que tienen status 4

		else {
			parent[destIdx] = originIdx;
			// if (animateAll) {

			current = malloc(sizeof(HistoryNode));
			current->before = tail;
			current->after = NULL;
			current->current = *sortedEdges[i];
			current->status = 1;
      current->comparisons = ++c;
			tail->after = current;
			tail = current;
			// }
			out++;
			if (out == n - 1) break;
		}
		// printf("%f\n", sortedEdges[i]->length);
	}

	clock_t end = clock();
	double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    
  printf("kruskal se demoro %f segundos de tiempo de cpu con %d vertices\n", time_taken, data->i);

	return time_taken;
}