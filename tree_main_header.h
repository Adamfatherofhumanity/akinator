#ifndef TREE_MAIN_HEADER_H

#define TREE_MAIN_HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <io.h>

#ifdef DEBUG
    #define DBG(...) __VA_ARGS__
    #define DUMPDIR_NAME "dump"
    #define TREEVERIF(state, rtrn) \
        do { \
            TreeVerify(node, err, func, file, line, (state), __FUNCTION__, __FILE__, __LINE__); \
            if (*err != NO_ERRORS) \
            { \
                printf("[ERROR] " state " %s() at %s:%d called by %s() at %s:%d\n", \
                    __FUNCTION__, __FILE__, __LINE__, func, file, line); \
                return rtrn; \
            } \
        } while (0)
#else
    #define DBG(...) 
    #define DUMPDIR_NAME 
    #define TREEVERIF(state, rtrn) 
    #define NDEBUG 
#endif

#include <assert.h>

typedef char* node_data_t;
#define NODE_DATA_T_SPEC "%s"
typedef int err_id;
typedef const char* err_name;

struct buffer_struct
{
    char* buf;
    size_t size;
    size_t idx;
};

const int CODE_OF_CTRL_Z = 26;

const size_t MAXLEN_DUMPNAME = 128;
const size_t MAXLEN_COMMAND  = 256;
const size_t MAXLEN_ANSWER   = 256;
#define NODE_DATA_T_SPEC_FOR_FILE "%255[^()]"
#define NODE_DATA_T_SPEC_FOR_AKINATOR "%255[^\n]"

const char* LIGHTRED    = "#FF9999";
const char* LIGHTORANGE = "#FFCC66";
const char* LIGHTYELLOW = "#FFFF99";
const char* LIGHTGREEN  = "#99FF99";

struct error_struct
{
    err_id err_id;
    err_name err_name;
};
const size_t N_OF_ERRORs = 10;
enum errors
{
    NO_ERRORS             = 0,
    ALLOCATION_ERROR      = 1,
    NULL_DATA             = 1 << 1,
    PARENT_ERROR          = 1 << 2,
    PARENT_AND_DATA_ERROR = 1 << 3,
    NULL_PTR              = 1 << 4,
    PNG_DIDNT_CREATED     = 1 << 5,
    HTML_DIDNT_CREATED    = 1 << 6,
    INPUT_DIDNT_OPENED    = 1 << 7,
    OUTPUT_DIDNT_OPENED   = 1 << 8
};
const error_struct errors[N_OF_ERRORs] = {{NO_ERRORS,             "NO ERRORS"            },
                                          {ALLOCATION_ERROR,      "CALLOCATION ERROR"    },
                                          {NULL_DATA,             "NULL DATA"            },
                                          {PARENT_ERROR,          "PARENT ERROR"         },
                                          {PARENT_AND_DATA_ERROR, "PARENT AND DATA ERROR"},
                                          {NULL_PTR,              "NULL PTR"             },
                                          {PNG_DIDNT_CREATED,     "PNG DIDNT CREATED"    },
                                          {HTML_DIDNT_CREATED,    "HTML DIDNT CREATED"   },
                                          {INPUT_DIDNT_OPENED,    "INPUT DIDNT OPENED"   },
                                          {OUTPUT_DIDNT_OPENED,   "OUTPUT DIDNT OPENED"  }};

const node_data_t NO_DATA = NULL;
struct tree_node
{
    node_data_t data = NO_DATA;
    tree_node* left;
    tree_node* right;
    tree_node* parent;
};
const tree_node* NO_NODE = NULL;

#include "tree_functions.h"

#ifdef DEBUG
    #include "tree_debug.h"
#endif

#endif