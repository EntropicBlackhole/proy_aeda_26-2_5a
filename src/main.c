#include <stdio.h>

#include "raylib.h"
#include "../include/types.h"

#include "../include/input.h"
#include "../include/modeling.h"
#include "../include/visualise.h"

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

    Data data = interpretData(raw_data);

    drawArchipelago(&data);

    return 0;
}