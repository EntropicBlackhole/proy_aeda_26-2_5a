  #ifndef TYPES_H
  #define TYPES_H

  #define FRED "\x1b[31m"
  #define FGREEN "\x1b[32m"
  #define FYELLOW "\x1b[33m"
  #define FBLUE "\x1b[34m"
  #define FMAGENTA "\x1b[35m"
  #define FCYAN "\x1b[36m"
  #define FRESET "\x1b[0m"

  #define FERROR "\x1b[1;31m"
  #define FSUCC "\x1b[1;32m"
  #define FMSG "\x1b[1;34m"
  #define FWARN "\x1b[1;35m"

  typedef struct Island {
    float x;
    float y;
    float r;
    float terrain_cost;
  } Island;

  typedef struct Bridge {
    Island* orig;
    Island* dest;
    float length;
    unsigned int banned : 1;
  } Bridge;

  typedef struct Data {
    Island* islands;
    Bridge* bridges;
    int i, b;
  } Data;

  /*
    Doubly-linked list that acts as a timeline of an algorithm's edge spanning
    across a graph.
  */
  typedef struct HistoryNode {
    Bridge current;
    int status;
    int comparisons;
    struct HistoryNode* before;
    struct HistoryNode* after;
  } HistoryNode;

  #endif