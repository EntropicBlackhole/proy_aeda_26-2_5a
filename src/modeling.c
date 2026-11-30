#include "../include/modeling.h"

#include "../include/types.h"

#define R_ISLANDS 0
#define R_NOTDEF -1

#define MAX_ISLANDS 256

int getNode(char* data, Island* dest) {
  float x, y, r, t;

  int status = sscanf(data, "%f %f %f %f", &x, &y, &r, &t);
  if (status < 4) {
    printf(FERROR "syntax error:" FRESET
                  " input for Island expected 4 arguments, but got %d.\n",
           status);
    return 0;
  }

  Island node = {x, y, r, t};

  *dest = node;
  return 1;
}

Data interpretData(char** data) {
  int n = 0;

  Island* islands = calloc(MAX_ISLANDS, sizeof(Island));

  int read_mode = R_NOTDEF;

  int kill_switch = 0;
  for (int i = 0; data[i] != NULL; i++) {
    if (data[i][0] == '?' || data[i][0] == '\n') continue;

    if (kill_switch) {
      islands = NULL;
      n = -1;
      break;
    }

    if (data[i][0] == ' ' || data[i][0] == '\t') {
      if (n == 0 && read_mode != R_ISLANDS && read_mode != R_NOTDEF) {
        printf(FERROR "syntax error:" FRESET
                      " islands section (i) must be declared first.\n");
        // bocchi
      }

      switch (read_mode) {
        case R_ISLANDS:
          if (!getNode(data[i], islands + n)) {
            // printf("(explodes)\n\n");
            kill_switch = 1;
          }
          n++;
          break;

        case R_NOTDEF:
          printf(FERROR
                 "syntax error:" FRESET
                 " element entry orphaned. perhaps a section is missing?\n");
          break;
      }
    } else {
      // we expect first char to be identifier and second char to be ':' token.
      char id = data[i][0];

      if (data[i][1] != ':') {
        printf(FERROR "syntax error:" FRESET
                      " expected token ':' after section identifier. perhaps "
                      "identifier is too long?\n");
        // wuwuwu
      }

      switch (id) {
        case 'i':
          read_mode = R_ISLANDS;
          break;
        default:
          read_mode = R_NOTDEF;
          printf(FERROR "syntax error:" FRESET
                        " identifier '%c' doesn't match any section.\n",
                 id);
          // err
      }
    }
  }

  Data out = {islands, NULL, n, 0};

  return out;
}

