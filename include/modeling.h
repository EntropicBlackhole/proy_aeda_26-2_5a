#ifndef MODELLING_H
#define MODELLING_H

#include <stdio.h>
#include <stdlib.h>  // creo q esto deberia ir en modeling.c

#include "types.h"

Data interpretData(char** data);

int getIsland(char* data, Island* dest);

#endif