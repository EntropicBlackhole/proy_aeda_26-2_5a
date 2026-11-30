#include <stdio.h>
#include <math.h>
#include "raylib.h"
#include "../include/types.h"

#include "../include/input.h"
#include "../include/modeling.h"
#include "../include/visualise.h"
#include "../include/analysis.h"

int main(int argc, char** argv) {
    SetTraceLogLevel(LOG_NONE);

    FILE* file;
    char path[64] = "samples/input.txt";
    if (argc >= 2) {
        strcpy(path, argv[1]);  // !! wtf se raya con char pointer

        if (argc > 2) {
        printf(FWARN "warning:" FRESET " expected 1 argument, but got %d. extra arguments will be ignored.\n", argc - 1);
        }
    }

    if (!getFile(&file, path)) {
        printf(FERROR "error:" FRESET " file '%s' could not be found.\n", path);
        return 1;
    }

    char** raw_data = (char**)malloc(2048 * 256 * sizeof(char));
    fetchData(file, &raw_data);

    // TEST FOR RAW DATA
    // for (int i = 0; raw_data[i] != NULL; i++) {
    //     printf("%s", raw_data[i]);
    // }
    // printf("wa\n");
    Data data = interpretData(raw_data);
    data.bridges = calloc((data.i - 1) * (data.i) / 2, sizeof(Bridge));
    // printf("wa\n");

    // connect all vertices to all other vertices
    for (int i = 0; i < data.i; i++) {
    //   printf("wa\n");

      for (int j = i; j < data.i; j++) {
        if (i <= j) {
          data.bridges[data.b++] = (Bridge){
              .orig = &(data.islands[i]),
              .dest = &(data.islands[j]),
              .length = sqrt(pow(data.islands[i].x - data.islands[j].x, 2) +
                             pow(data.islands[i].y - data.islands[j].y, 2))};
        }
      }
    }

    // Bridge* output;
    // kruskal(data.islands, data.bridges, data.i, data.b, output);
    drawArchipelago(&data);

    return 0;
}