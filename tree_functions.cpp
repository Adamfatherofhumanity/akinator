#include "tree_main_header.h"

buffer_struct CreateAndFillBuffer(err_id* err, FILE* fp_save)
{
    buffer_struct buffer = {};

    struct stat statistics = {};
    fstat(fileno(fp_save), &statistics);
    size_t size = statistics.st_size;
    buffer.size = size;

    char* buf = (char *) calloc(size + 1, sizeof(char));
    if (!buf)
    {
        *err |= ALLOCATION_ERROR;
        return buffer;
    }

    fread(buf, sizeof(char), size, fp_save);
    buffer.buf = buf;

    return buffer;
}

void TreeReadFromFileImp(tree_node* node, err_id* err, buffer_struct* buffer)
{
    buffer->idx++;

    static size_t n_readed_symb = 0;
    static char buf[MAXLEN_ANSWER] = {};

    if (buffer->idx >= buffer->size) return;

    if (sscanf(buffer->buf + buffer->idx, NODE_DATA_T_SPEC_FOR_FILE "%n", buf, &n_readed_symb) != 1) return;
    buffer->idx += n_readed_symb;

    node_data_t data = strdup(buf);
    if (!data)
    {
        *err |= ALLOCATION_ERROR;
        return;
    }
    TreeSetData(node, data, err);

    if (buffer->buf[buffer->idx] == ')')
    {
        buffer->idx++;
        return;
    }

    TreeAddNewLeftNodeImp (node, NO_DATA, err);
    TreeAddNewRightNodeImp(node, NO_DATA, err);

    TreeReadFromFileImp(TreeGetLeft (node, err), err, buffer);
    TreeReadFromFileImp(TreeGetRight(node, err), err, buffer);

    buffer->idx++;
}

void TreeReadFromFile(tree_node* node, err_id* err, FILE *fp_save
                      DBG(, const char *func, const char *file, const unsigned int line)) //format of file: (...(...(...)(...))(...(...)(...))) (full binary tree)
{
    assert(node);
    assert(err);
    assert(fp_save);

    buffer_struct buffer = CreateAndFillBuffer(err, fp_save);

    TreeReadFromFileImp(node, err, &buffer);

    free(buffer.buf);

    TREEVERIF("after", );
}

void TreeSaveInFileImp(tree_node* node, err_id* err, FILE *fp_save)
{
    fprintf(fp_save, "(" NODE_DATA_T_SPEC, TreeGetData(node, err));

    tree_node* left  = TreeGetLeft (node, err);
    tree_node* right = TreeGetRight(node, err);
    if (left)  TreeSaveInFileImp(left,  err, fp_save);
    if (right) TreeSaveInFileImp(right, err, fp_save);

    fprintf(fp_save, ")");
}

void TreeSaveInFile(tree_node* node, err_id* err, FILE *fp_save
                    DBG(, const char *func, const char *file, const unsigned int line))
{
    TREEVERIF("before", );
    assert(fp_save);
    
    TreeSaveInFileImp(node, err, fp_save);
}

tree_node* TreeCreateRoot(node_data_t data, err_id* err)
{
    assert(err);

    tree_node* node = (tree_node*) calloc(1, sizeof(tree_node));
    if (!node)
    {
        *err |= ALLOCATION_ERROR;
        return (tree_node*) NO_NODE;
    }

    TreeSetData(node, data, err);

    return node;
}

tree_node* TreeCreateNewNode(tree_node* parent, node_data_t data, err_id* err)
{
    assert(parent);
    assert(err);

    tree_node* node = (tree_node*) calloc(1, sizeof(tree_node));
    if (!node)
    {
        *err |= ALLOCATION_ERROR;
        return (tree_node*) NO_NODE;
    }

    TreeSetData(node, data, err);
    TreeSetParent(node, parent, err);

    return node;
}

void TreeAddNewLeftNodeImp(tree_node* node, node_data_t data, err_id* err)
{
    if (!TreeGetLeft(node, err))
    {
        tree_node* left = TreeCreateNewNode(node, data, err);
        if (*err != NO_ERRORS) return;
        TreeSetLeft(node, left, err);
    }
}

void TreeAddNewRightNodeImp(tree_node* node, node_data_t data, err_id* err)
{
    if (!TreeGetRight(node, err))
    {
        tree_node* right = TreeCreateNewNode(node, data, err);
        if (*err != NO_ERRORS) return;
        TreeSetRight(node, right, err);
    }
}

void TreeAddNewLeftNode(tree_node* node, node_data_t data, err_id* err
                        DBG(, const char *func, const char *file, const unsigned int line))
{
    TREEVERIF("before", );

    TreeAddNewLeftNodeImp(node, data, err);

    TREEVERIF("after", );
}

void TreeAddNewRightNode(tree_node* node, node_data_t data, err_id* err
                         DBG(, const char *func, const char *file, const unsigned int line))
{
    TREEVERIF("before", );

    TreeAddNewRightNodeImp(node, data, err);

    TREEVERIF("after", );
}

void TreeDelNode(tree_node* node, err_id* err)
{
    tree_node* parent = TreeGetParent(node, err);
    free(TreeGetData(node, err));
    free(node);
    if (parent && TreeGetLeft (parent, err) == node) TreeSetLeft (parent, (tree_node*) NO_NODE, err);
    if (parent && TreeGetRight(parent, err) == node) TreeSetRight(parent, (tree_node*) NO_NODE, err);
}

void TreeDelSubTreeImp(tree_node* node, err_id* err)
{
    tree_node* left  = TreeGetLeft (node, err);
    tree_node* right = TreeGetRight(node, err);
    if (left)  TreeDelSubTreeImp(left,  err);
    if (right) TreeDelSubTreeImp(right, err);

    TreeDelNode(node, err);
}

void TreeDelSubTree(tree_node* node, err_id* err                                        //all data and nodes in subtree must be allocated in dynamic memory
                    DBG(, const char *func, const char *file, const unsigned int line)) //because this is del func, there is no verifying (for del broken trees)
{
    assert(node);
    assert(err);

    TreeDelSubTreeImp(node, err);
}

node_data_t TreeGetData(tree_node* node, err_id* err)
{
    return node->data;
}

tree_node* TreeGetLeft(tree_node* node, err_id* err)
{
    return node->left;
}

tree_node* TreeGetRight(tree_node* node, err_id* err)
{
    return node->right;
}

tree_node* TreeGetParent(tree_node* node, err_id* err)
{
    return node->parent;
}

const char* TreeGetErrorName(err_id err_id)
{
    for (size_t i = 0; i < N_OF_ERRORs; i++) if (errors[i].err_id == err_id) return errors[i].err_name;
    return "UNKNOWN ERROR";
}

void TreeSetData(tree_node* node, node_data_t data, err_id* err)
{
    node->data = data;
}

void TreeSetLeft(tree_node* node, tree_node* left, err_id* err)
{
    node->left = left;
}

void TreeSetRight(tree_node* node, tree_node* right, err_id* err)
{
    node->right = right;
}

void TreeSetParent(tree_node* node, tree_node* parent, err_id* err)
{
    node->parent = parent;
}