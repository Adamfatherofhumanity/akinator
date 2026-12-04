#ifndef TREE_DEBUG_H

#define TREE_DEBUG_H

void TreeVerify    (tree_node* node, err_id* err,
                    const char *call_func, const char *call_file, int call_line,
                    const char *state, const char *func, const char *file, int line);
void TreeNodeVerify(tree_node* node, err_id* err, tree_node* err_types, bool is_root);

void TreeGenerateTextDump(tree_node* node, err_id* err,
                          const char *call_func, const char *call_file, int call_line,
                          const char *state, const char *func, const char *file, int line);

void TreeGeneratePNGGraphDump    (size_t dump_idx, err_id* err);
void TreeGenerateDOTGraphDump    (tree_node* node, tree_node* err_types, err_id* err);
void TreeNodeGenerateDOTGraphDump(tree_node* node, err_id* err, tree_node* err_types,
                                  bool is_root, size_t n_parent, size_t* n_curr, const char* answer, FILE *fp_dump);

void MakeDumpDir(void);

void MakeHTMLDump(err_id *err);

#endif