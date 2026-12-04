#include "tree_main_header.h"

static size_t n_of_dump = 0;

void TreeVerify(tree_node* node, err_id* err,
                const char *call_func, const char *call_file, int call_line,
                const char *state, const char *func, const char *file, int line)
{
    assert(node);
    assert(err);

    *err = NO_ERRORS;

    tree_node* err_types = (tree_node* ) calloc(1, sizeof(tree_node));
    if (!err_types)
    {
        *err |= ALLOCATION_ERROR;
        return;
    }

    bool is_root = true;
    TreeNodeVerify(node, err, err_types, is_root);

    n_of_dump++;
    TreeGenerateTextDump(node, err, call_func, call_file, call_line, state, func, file, line);
    TreeGenerateDOTGraphDump(node, err_types, err);

    TreeDelSubTreeImp(err_types, err);
}

void TreeNodeVerify(tree_node* node, err_id* err, tree_node* err_types, bool is_root)
{
    if (is_root)
    {
        if (!TreeGetData(node, err)) TreeSetData(err_types, strdup(TreeGetErrorName(NULL_DATA)), err);
        else                      TreeSetData(err_types, strdup(TreeGetErrorName(NO_ERRORS)), err);
        is_root = false;
    }

    tree_node* left  = TreeGetLeft (node, err);
    tree_node* right = TreeGetRight(node, err);
    if (left)
    {
        tree_node* parent = TreeGetParent(left, err);
        node_data_t data  = TreeGetData  (left, err);

        if (node != parent) *err |= PARENT_ERROR;
        if (!data)          *err |= NULL_DATA;

        if (node != parent && !data) TreeAddNewLeftNodeImp(err_types, strdup(TreeGetErrorName(PARENT_AND_DATA_ERROR)), err);
        else if (node != parent)     TreeAddNewLeftNodeImp(err_types, strdup(TreeGetErrorName(PARENT_ERROR)),          err);
        else if (!data)              TreeAddNewLeftNodeImp(err_types, strdup(TreeGetErrorName(NULL_DATA)),             err);
        else                         TreeAddNewLeftNodeImp(err_types, strdup(TreeGetErrorName(NO_ERRORS)),             err);

        TreeNodeVerify(left, err, TreeGetLeft(err_types, err), is_root);
    }
    if (right)
    {
        tree_node* parent = TreeGetParent(right, err);
        node_data_t data  = TreeGetData  (right, err);

        if (node != parent) *err |= PARENT_ERROR;
        if (!data)          *err |= NULL_DATA;

        if (node != parent && !data) TreeAddNewRightNodeImp(err_types, strdup(TreeGetErrorName(PARENT_AND_DATA_ERROR)), err);
        else if (node != parent)     TreeAddNewRightNodeImp(err_types, strdup(TreeGetErrorName(PARENT_ERROR)),          err);
        else if (!data)              TreeAddNewRightNodeImp(err_types, strdup(TreeGetErrorName(NULL_DATA)),             err);
        else                         TreeAddNewRightNodeImp(err_types, strdup(TreeGetErrorName(NO_ERRORS)),             err);

        TreeNodeVerify(right, err, TreeGetRight(err_types, err), is_root);
    }

}

void TreeGenerateTextDump(tree_node* node, err_id* err,
                          const char *call_func, const char *call_file, int call_line,
                          const char *state, const char *func, const char *file, int line)
{
    char dumpname[MAXLEN_DUMPNAME] = "";
    snprintf(dumpname, MAXLEN_DUMPNAME, DUMPDIR_NAME "/tree%d.log", n_of_dump);
    FILE *fp_dump = fopen(dumpname, "w");
    if (!fp_dump) return;
    
    size_t counter = 0;
    fprintf(fp_dump, __TIME__ " " __DATE__ " %s %s() at %s:%d called by %s() at %s:%d\n",
            state, func, file, line, call_func, call_file, call_line);
    for (size_t i = 0; i < N_OF_ERRORs; i++) if (*err & errors[i].err_id)
    {
        fprintf(fp_dump, "<%s>", errors[i].err_name);
        counter++;
    }
    if (!counter) fprintf(fp_dump, "<%s>", errors[NO_ERRORS].err_name);
    fprintf(fp_dump, " in tree[%p]\n", node);

    fclose(fp_dump);
}

void TreeGeneratePNGGraphDump(size_t dump_idx, err_id* err)
{
    char command[MAXLEN_COMMAND] = "";
    snprintf(command, MAXLEN_COMMAND, "dot -Tpng " DUMPDIR_NAME "/tree%d.dot -o " DUMPDIR_NAME "/tree%d.png", dump_idx, dump_idx);
    if(system(command) != 0) *err |= PNG_DIDNT_CREATED;
}

void TreeGenerateDOTGraphDump(tree_node* node, tree_node* err_types, err_id* err)
{
    char dumpname[MAXLEN_DUMPNAME] = "";
    snprintf(dumpname, MAXLEN_DUMPNAME, DUMPDIR_NAME "/tree%d.dot", n_of_dump);
    FILE *fp_dump = fopen(dumpname, "w");
    if (!fp_dump) return;

    fprintf(fp_dump, "digraph TREE\n{\n");
    fprintf(fp_dump, "\trankdir=TB;\n");
    fprintf(fp_dump, "\tnode [shape=Mrecord, fontname=\"Courier\", fontsize=14];\n");
    fprintf(fp_dump, "\tedge [fontname=\"Courier\", fontsize=14];\n");

    bool is_root = true;
    size_t n_parent = 1;
    size_t n_curr  = 1;
    const char* answer = NULL;
    TreeNodeGenerateDOTGraphDump(node, err, err_types, is_root, n_parent, &n_curr, answer, fp_dump);

    fprintf(fp_dump, "}\n");
    fclose(fp_dump);
}

void TreeNodeGenerateDOTGraphDump(tree_node* node, err_id* err, tree_node* err_types, bool is_root, size_t n_parent, size_t* n_curr, const char* answer, FILE *fp_dump)
{
    const char* fill = NULL;
    node_data_t err_type = TreeGetData(err_types, err);

    if (!strcmp(err_type, TreeGetErrorName(PARENT_AND_DATA_ERROR))) fill = LIGHTRED;
    else if (!strcmp(err_type, TreeGetErrorName(NULL_DATA)))        fill = LIGHTORANGE;
    else if (!strcmp(err_type, TreeGetErrorName(PARENT_ERROR)))     fill = LIGHTYELLOW;
    else                                                          fill = LIGHTGREEN;

    tree_node* left  = TreeGetLeft (node, err);
    tree_node* right = TreeGetRight(node, err);

    fprintf(fp_dump, "\tn%d [label=\"{p=%p | %s | {l=%p | r=%p}}\", style=filled, fillcolor=\"%s\"];\n", 
            *n_curr, TreeGetParent(node, err), TreeGetData(node, err), left, right, fill);

    if (is_root) is_root = false;
    else fprintf(fp_dump, "\tn%d -> n%d [label=\"%s\", color=green];\n", n_parent, *n_curr, answer);

    n_parent = *n_curr;
    
    (*n_curr)++;
    if (left) TreeNodeGenerateDOTGraphDump(left,  err, TreeGetLeft(err_types, err), is_root, n_parent, n_curr, "yes", fp_dump);

    (*n_curr)++;
    if (right) TreeNodeGenerateDOTGraphDump(right, err, TreeGetRight(err_types, err), is_root, n_parent, n_curr, "no", fp_dump);
}

void MakeDumpDir(void)
{
    system("if not exist " DUMPDIR_NAME " mkdir " DUMPDIR_NAME);
}

void MakeHTMLDump(err_id *err)
{
    assert(err);

    char command[MAXLEN_COMMAND]  = "";

    for (size_t i = 1; i <= n_of_dump; i++) TreeGeneratePNGGraphDump(i, err);

    FILE *fp_dump = fopen("dump.html", "w");
    if (!fp_dump)
    {
        *err |= HTML_DIDNT_CREATED;
        return;
    }

    fprintf(fp_dump, "<!doctype html><html><head><meta charset=\"utf-8\">"
                     "<title>TREE dumps</title></head><body>\n");

    for (size_t i = 1; i <= n_of_dump; i++)
    {
        fprintf(fp_dump, "<h3>dump %d</h3>\n", i);
        fprintf(fp_dump, "<iframe src=\"" DUMPDIR_NAME "/tree%d.log\" width=\"100%%\" height=\"100\"></iframe>\n", i);
        fprintf(fp_dump, "<img src=\"" DUMPDIR_NAME "/tree%d.png\"><hr>\n", i);
    }

    fprintf(fp_dump, "</body></html>\n");
    fclose(fp_dump);

    snprintf(command, MAXLEN_COMMAND, "start \"\" dump.html");
    system(command);
}