#ifndef TREE_FUNCTIONS_H

#define TREE_FUNCTIONS_H

buffer_struct CreateAndFillBuffer(err_id* err, FILE* fp_save);
void TreeReadFromFileImp(tree_node* node, err_id* err, buffer_struct* buffer);
void TreeReadFromFile   (tree_node* node, err_id* err, FILE *fp_save
                         DBG(, const char *func, const char *file, const unsigned int line)); //format of file: (...(...(...)(...))(...(...)(...))) (full binary tree)

void TreeSaveInFileImp(tree_node* node, err_id* err, FILE *fp_save);
void TreeSaveInFile   (tree_node* node, err_id* err, FILE *fp_save
                       DBG(, const char *func, const char *file, const unsigned int line));

tree_node* TreeCreateRoot   (node_data_t data, err_id* err);
tree_node* TreeCreateNewNode(tree_node* parent, node_data_t data, err_id* err);

void TreeAddNewLeftNodeImp (tree_node* node, node_data_t data, err_id* err);
void TreeAddNewRightNodeImp(tree_node* node, node_data_t data, err_id* err);
void TreeAddNewLeftNode (tree_node* node, node_data_t data, err_id* err
                         DBG(, const char *func, const char *file, const unsigned int line));
void TreeAddNewRightNode(tree_node* node, node_data_t data, err_id* err
                         DBG(, const char *func, const char *file, const unsigned int line));

void TreeDelNode      (tree_node* node, err_id* err);
void TreeDelSubTreeImp(tree_node* node, err_id* err);
void TreeDelSubTree   (tree_node* node, err_id* err                                         //all data and nodes in subtree must be allocated in dynamic memory
                       DBG(, const char *func, const char *file, const unsigned int line)); //because this is del func, there is no verifying (for del broken trees)

node_data_t TreeGetData  (tree_node* node, err_id* err);
tree_node*  TreeGetLeft  (tree_node* node, err_id* err);
tree_node*  TreeGetRight (tree_node* node, err_id* err);
tree_node*  TreeGetParent(tree_node* node, err_id* err);

const char* TreeGetErrorName(err_id err_id);

void TreeSetData  (tree_node* node, node_data_t data,  err_id* err);
void TreeSetLeft  (tree_node* node, tree_node* left,   err_id* err);
void TreeSetRight (tree_node* node, tree_node* right,  err_id* err);
void TreeSetParent(tree_node* node, tree_node* parent, err_id* err);

#endif