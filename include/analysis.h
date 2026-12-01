#ifndef ANALYSIS_H
#define ANALYSIS_H

#include <stdio.h>
#include <stdlib.h>

#include "types.h"

/* retorna cantidad de aristas entre los nodos, y retorna via output el mst */
double kruskal(Data* data, HistoryNode* root, int animateAll);

double prim(Data* data, HistoryNode* root, int animateAll);

#endif