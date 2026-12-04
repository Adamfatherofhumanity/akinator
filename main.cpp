#include "tree_main_header.h"
#include "tree_functions.cpp"
#ifdef DEBUG
    #include "tree_debug.cpp"
#endif

tree_node* TreeFill(const char* filename, err_id* err);

void AkinatorRun(tree_node* tree, err_id* err);

void TreeFflush(const char* filename, tree_node* tree, err_id* err);

node_data_t AkinatorAskQuestion(tree_node* node, err_id* err);

void AkinatorPrintSuccessAnswer(void);
void AkinatorPrintWhoQuestion(void);
void AkinatorPrintDifferenceQuestion(node_data_t true_answer, node_data_t false_answer);
void AkinatorPrintStudiedMessage(void);

node_data_t AkinatorGetTrueAnswer(void);
node_data_t AkinatorGetNewQuestion(void);

void AkinatorRememberTrueAnswer(node_data_t true_answer, node_data_t old_answer, node_data_t new_question, err_id* err);

void AkinatorImp(tree_node* node, err_id* err);
void Akinator   (tree_node* node, err_id* err
                 DBG(, const char *func, const char *file, const unsigned int line));

void PrintWantToContinueQuestion(void);

void PrintYesOrNoMenu             (void);
void PrintInvalidYesOrNoMenuAnswer(void);
bool CheckYesOrNoMenuAnswer       (void);

bool CheckString(void);
void SkipString (void);

int main(int argc, char* argv[])
{
    DBG(MakeDumpDir();)
    err_id err = NO_ERRORS;
    tree_node* tree = TreeFill(argv[1], &err);

    AkinatorRun(tree, &err);

    TreeFflush(argv[2], tree, &err);

    TreeDelSubTree(tree, &err DBG(, __FUNCTION__, __FILE__, __LINE__));
    DBG(MakeHTMLDump(&err);)
    
    return 0;
}

tree_node* TreeFill(const char* filename, err_id* err)
{
    tree_node* tree = TreeCreateRoot(NO_DATA, err);
    FILE *fp_input = fopen(filename, "r");
    if (!fp_input)
    {
        free(tree);
        printf("%s", TreeGetErrorName(INPUT_DIDNT_OPENED));
        return tree;
    }
    TreeReadFromFile(tree, err, fp_input DBG(, __FUNCTION__, __FILE__, __LINE__));
    fclose(fp_input);
    return tree;
}

void AkinatorRun(tree_node* tree, err_id* err)
{
    bool need_to_continue = true;
    while(need_to_continue)
    {
        Akinator(tree, err DBG(, __FUNCTION__, __FILE__, __LINE__));
        PrintWantToContinueQuestion();
        need_to_continue = CheckYesOrNoMenuAnswer();
    }
}

void TreeFflush(const char* filename, tree_node* tree, err_id* err)
{
    FILE *fp_output = fopen(filename, "w");
    if (!fp_output)
    {
        printf("%s", TreeGetErrorName(OUTPUT_DIDNT_OPENED));
        return;
    }
    TreeSaveInFile(tree, err, fp_output DBG(, __FUNCTION__, __FILE__, __LINE__));
    fclose(fp_output);
}

node_data_t AkinatorAskQuestion(tree_node* node, err_id* err)
{
    node_data_t question = TreeGetData(node, err); 
    printf(NODE_DATA_T_SPEC "?\n", question);
    return question;
}

void AkinatorPrintSuccessAnswer(void)
{
    printf("ugadal!\n\n");
}

void AkinatorPrintWhoQuestion(void)
{
    printf("a kto?\n");
}

void AkinatorPrintDifferenceQuestion(node_data_t true_answer, node_data_t false_answer)
{
    printf("chem " NODE_DATA_T_SPEC " otlichaetsya ot " NODE_DATA_T_SPEC "?\n", true_answer, false_answer);
}

void AkinatorPrintStudiedMessage(void)
{
    printf("budu znat!\n\n");
}

node_data_t AkinatorGetTrueAnswer(void)
{
    AkinatorPrintWhoQuestion();
    static char buf[MAXLEN_ANSWER] = {};
    if (scanf(NODE_DATA_T_SPEC_FOR_AKINATOR, buf) != 1) return NO_DATA;
    node_data_t true_answer = strdup(buf);
    SkipString();
    return true_answer;
}

node_data_t AkinatorGetNewQuestion(node_data_t true_answer, node_data_t old_answer)
{
    AkinatorPrintDifferenceQuestion(true_answer, old_answer);
    static char buf[MAXLEN_ANSWER] = {};
    if (scanf(NODE_DATA_T_SPEC_FOR_AKINATOR, buf) != 1) return NO_DATA;
    node_data_t new_question = strdup(buf);
    SkipString();
    return new_question;
}

void AkinatorRememberTrueAnswer(tree_node* node, node_data_t true_answer, node_data_t old_answer, node_data_t new_question, err_id* err)
{
    TreeAddNewLeftNodeImp (node, true_answer, err);
    TreeAddNewRightNodeImp(node, old_answer,  err);
    TreeSetData(node, new_question, err);
    AkinatorPrintStudiedMessage();
}

void AkinatorImp(tree_node* node, err_id* err)
{
    node_data_t question = AkinatorAskQuestion(node, err); 
    bool answer = CheckYesOrNoMenuAnswer();
    if (answer)
    {
        tree_node* left = TreeGetLeft(node, err);
        if (left) AkinatorImp(left, err);
        else AkinatorPrintSuccessAnswer();
    }
    else
    {
        tree_node* right = TreeGetRight(node, err);
        if (right) AkinatorImp(right, err);
        else 
        {
            node_data_t true_answer = AkinatorGetTrueAnswer();
            node_data_t new_question = AkinatorGetNewQuestion(true_answer, question);
            AkinatorRememberTrueAnswer(node, true_answer, question, new_question, err);
        }
    }

}

void Akinator(tree_node* node, err_id* err
              DBG(, const char *func, const char *file, const unsigned int line))
{
    TREEVERIF("before", );

    AkinatorImp(node, err);

    TREEVERIF("after", );
}

void PrintWantToContinueQuestion(void)
{
    printf("\nwant to continue?\n");
}

void PrintYesOrNoMenu(void)
{
    printf("y) da\n"
           "n) net\n");
}

void PrintInvalidYesOrNoMenuAnswer(void)
{
    printf("prinimayutsya tolko otveti y(Y)/n(N): ");
}

bool CheckYesOrNoMenuAnswer(void)
{
    PrintYesOrNoMenu();
    int answer = 0;
    while (1)
    {
        while (isspace(answer = getchar()));
        if (answer == 'y' || answer == 'Y')
        {
            if (CheckString()) return true;
        }
        else if (answer == 'n' || answer == 'N')
        {
            if (CheckString()) return false;
        }
        else SkipString();
        PrintInvalidYesOrNoMenuAnswer();
    }
}

bool CheckString(void)
{
    int ch = 0;
    while (isspace(ch = getchar())) if (ch == '\n') return true;
    if (ch != CODE_OF_CTRL_Z && ch != EOF) SkipString();
    return false;
}

void SkipString(void)
{
    int ch = 0;
    while ((ch = getchar()) != CODE_OF_CTRL_Z && ch != '\n' && ch != EOF);
}