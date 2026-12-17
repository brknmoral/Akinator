#ifndef __TREE_H__
#define __TREE_H__
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define RESET   "\033[0m"

/*Some dbg macroses*/
#define SAY_FUNC(   func_name){printf("Im in %s\n", func_name);}
#define DUMP_PEREM( name_x, x){printf("%s == <%d>\n", name_x, x);}

/*my macros*/
#define MAKEPROBLEM(ret_value, ...){                                                \
    printf(RED"ERROR, err = %d, in %s:%d\n"RESET, ret_value, __FILE__, __LINE__); \
    printf("\n");                                                                   \
    return ret_value;                                                               \
}
#define WRITE_ERROR(ret_value, ...){                                                \
    printf(RED"ERROR, err = %d, in %s:%d\n"RESET, ret_value, __FILE__, __LINE__); \
    printf("\n");                                                                   \
    return NULL;                                                               \
}

/*Tree structure*/
struct Node
{
    char*  value;
    struct Node* left;
    struct Node* right;
    struct Node* parent;
    int          on_path;

};

/*List Errors*/
enum TREE_ERRORS
{
    TREE_OK           =  0,
    TREE_ERR_ZERO_PTR = -7,
    TREE_ERR_GR_DUMP  = -11,
    TREE_ERR_CMD_ARGS = -13,
};

int Tree_Init               (struct Node* root);
struct Node* Create_New_Node(char* data);
struct Node* Insert_New_Elem(struct Node* new_tree_elem , struct Node* node);
/*Аuxiliary functions*/
void Check_Empty_Tree       (struct Node* tree);
void Tree_Clear             (struct Node* node);
void Preorder_Dump          (struct Node* cur_node);
void Postorder_Dump         (struct Node* cur_node);
void Prefix_dump            (FILE* f);
void Dump_OneChild_Nodes    (struct Node* node);
int Tree_Dump_Start         (struct Node* root);
int Choose_Dump             (int* dump_mode);
int Max_Depth               (struct Node* node);
int Min_Depth               (struct Node* node);


#endif /*__TREE_H__*/