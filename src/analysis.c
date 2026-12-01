#include "../include/analysis.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int kruskal(Data* data, HistoryNode* root) {
  int n = data->i;
  int e = data->b;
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
          (sortedEdges[i]->length > sortedEdges[i + 1]->length)) {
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
    current = malloc(sizeof(HistoryNode));
    current->before = tail;
    current->after = NULL;
    current->current = *sortedEdges[i];
    current->status = 3;
    tail->after = current;
    tail = current;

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

      current = malloc(sizeof(HistoryNode));
      current->before = tail;
      current->after = NULL;
      current->current =
          (Bridge){.orig = nodeList[idx], .dest = nodeList[originIdx]};
      current->status = 4;

      tail->after = current;
      tail = current;

      originIdx = idx;
    }
    for (;;) {
      idx = parent[destIdx];
      if (idx == destIdx) break;

      current = malloc(sizeof(HistoryNode));
      current->before = tail;
      current->after = NULL;
      current->current = // si se q estoy creando un nuevo puente pero no voy agregar un for loop aca dentro solo para buscar un puntero
          (Bridge){.orig = nodeList[idx], .dest = nodeList[destIdx]};
      current->status = 4;
      tail->after = current;
      tail = current;

      destIdx = idx;
    }
    
    if (originIdx == destIdx) {
      current = malloc(sizeof(HistoryNode));
      current->before = tail;
      current->after = NULL;
      current->current = *sortedEdges[i];
      current->status = 0;
      tail->after = current;
      tail = current;

      continue;
    }

    // tenemos que despintar todos los puntos de historia que tienen status 4

    else {
      parent[destIdx] = originIdx;

      current = malloc(sizeof(HistoryNode));
      current->before = tail;
      current->after = NULL;
      current->current = *sortedEdges[i];
      current->status = 1;
      tail->after = current;
      tail = current;
      out++;
      if (out == n - 1) break;
    }
    // printf("%f\n", sortedEdges[i]->length);
  }
  return out;
}