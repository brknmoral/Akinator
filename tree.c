#include "tree.h"
#include "logs.h"
/*Constants*/
const int POISON_VALUE    = -17;
const int DUMP_STYLE      = 15;
/*Func Prototypes*/
/*Dump func*/
static int  Node_Dump       (const struct Node* node, FILE* f);
static void Tree_Dump       (struct Node* root, FILE* f);
static void End_Graphviz    (FILE* f);
static void Start_Graphviz  (FILE* f);

int Choose_Dump(int* dump_mode)
{
    printf("Input Dump mode\n");
    int tmp = scanf("%d", dump_mode);
    if (tmp != 1)
    {
        printf("Error input\n");
        return -EIO;
    }
    return 0;
}
    
int Tree_Init(struct Node* root)
{
    SAY_FUNC("Tree_Init");
    if (root == NULL){MAKEPROBLEM(TREE_ERR_ZERO_PTR);}

    root->value   = NULL;//POISON_VALUE;
    root->parent  = NULL;
    root->left    = NULL;
    root->right   = NULL;
    root->on_path = POISON_VALUE;
    
    return TREE_OK;
}

struct Node* Create_New_Node(char* data)
{
    struct Node* new_node = (struct Node*)calloc(1, sizeof(*new_node));

    if (new_node == NULL){WRITE_ERROR(TREE_ERR_ZERO_PTR);}

    new_node->value  = strdup(data);
    new_node->left   = NULL;
    new_node->right  = NULL;
    new_node->parent = NULL;

    return new_node;
}

struct Node* Insert_New_Elem( struct Node* new_tree_elem , struct Node* node)
{
    if(new_tree_elem == NULL)
    {
        return node; // just return tree ptr
    }

    if (node == NULL) 
    {
        return new_tree_elem;
    }

    printf(YELLOW "============================\n" RESET);
    SAY_FUNC("Insert_New_Elem");

    printf(PINK"Current Node Info:\n"RESET);
    printf("Node <%p>\n", node);
    printf("value = {%s}, left_ child = <%p>, right_child = <%p>, parent = <%p>\n",
           node->value,          node->left,       node->right,       node->parent);
    
    printf(GREEN "New node INFO:\n" RESET);
    printf("New_node <%p>\n", new_tree_elem);
    printf("value = {%s}, left_child = <%p>, right_child = <%p>, parent = <%p>\n",
           new_tree_elem->value, new_tree_elem->left, new_tree_elem->right, new_tree_elem->parent);
    

    if (new_tree_elem->value > node->value)
    {
        node->right = Insert_New_Elem(new_tree_elem, node->right);
        node->right->parent = node;

    }

    if (new_tree_elem->value <= node->value)
    {
        node->left = Insert_New_Elem(new_tree_elem, node->left);
        node->left->parent = node;
    }

    printf("\n");
    printf("After checks:\n");

    printf(PINK"Current Node Info:\n"RESET);
    printf("Node <%p>\n", node);
    printf("value = {%s}, left_ child = <%p>, right_child = <%p>, parent = <%p>\n",
           node->value,          node->left,       node->right,       node->parent);
    
    printf(GREEN "New node INFO:\n" RESET);
    printf("New_node <%p>\n", new_tree_elem);
    printf("value = {%s}, left_ child = <%p>, right_child = <%p>, parent = <%p>\n",
           new_tree_elem->value, new_tree_elem->left, new_tree_elem->right, new_tree_elem->parent);
    printf(BLUE"--------------------------\n"RESET);

    return node;
}

int Tree_Dump_Start(struct Node* root)
{
    FILE* f = fopen("TreeDump.dot","w");
    if (f == NULL)
    {
        MAKEPROBLEM(TREE_ERR_ZERO_PTR);
    }

    Start_Graphviz(f);
    //printf("Im going in Tree_Dump\n");
    Tree_Dump(root, f);

    End_Graphviz(f);

    fclose(f);

    int tmp = system("dot -Tpng -o TreeDump.png TreeDump.dot");
    if (tmp != 0)
    {
        MAKEPROBLEM(TREE_ERR_GR_DUMP);
    }
    return 0;
}

static void Tree_Dump(struct Node* root, FILE* f)
{
    if (root == NULL)
    return;
    
    Node_Dump(root, f);
    
    if (root->left != NULL) 
    {
        const char* arrow_style1 = root->on_path && root->left->on_path ? "[color = \"#9a0040\", penwidth=3]" : "";
        fprintf(f, "Elem%p -> Elem%p %s;\n", root, root->left, arrow_style1);

        Tree_Dump(root->left, f);
    }

    if (root->right != NULL) 
    {
        const char* arrow_style2 = root->on_path && root->right->on_path ? "[color = \"#9a0040\", penwidth=3]" : "";
        fprintf(f, "Elem%p -> Elem%p %s;\n", root, root->right, arrow_style2);

        Tree_Dump(root->right, f);
    }
}

static int Node_Dump(const struct Node* node, FILE* f)
{
    const char* dump_style = NULL;
    const char* fill_color = node->on_path ? "#103687" : "#fff8dc";
    const char* fontcolor = node->on_path ? "#ffc0cb" : "#5b5b5b";
    if (node->left == NULL && node->right == NULL){dump_style = "ellipse";}

    else{dump_style = "Mrecord";}

    if(node != 0)
    {
        fprintf(f,"Elem%p [style=filled, fontcolor = \"%s\", fillcolor= \"%s\", shape=%s,label=\"%s\" ]\n", node, fontcolor, fill_color, dump_style, node->value);
        //LOG_INFO("Elem%p [style=filled, fillcolor=\"#fff8dc\", shape=Mrecord,label=\"{data= %lg| {left_child = %p | right_child = %p}}\" ]\n",
        //        node, node->value, node->left, node->right);
        //fprintf(f, "Elem%p [style=filled, fillcolor=\"#fff8dc\", shape=%s,label=\"{data= %s| ptr = %p | parent = %p |{left_child = %p | right_child = %p}}\" ]\n",
        //               node, dump_style, node->value, node, node->parent, node->left, node->right);
        //LOG_ERROR("Elem%p [style=filled, fillcolor=\"#fff8dc\", shape=Mrecord,label=\"{data= %lg| ptr = %p | parent = %p |{left_child = %p | right_child = %p}}\" ]\n",
        //        node,  node->value,   node, node->parent       node->left, node->right);
    }
    return 0;
}

// void Choose_Operation(struct Node* root, void (*dump_function)(struct Node* node))
// {
//     dump_function(root);
// }

void Preorder_Dump(struct Node* cur_node)
{
    printf("(");
    printf("%s",cur_node->value);
    if (cur_node->left != NULL)
    {
        //printf(BLUE "value = {%lg}, left_child = <%p>, right_child = <%p>, parent = <%p>\n" RESET,
        // cur_node->value, cur_node->left, cur_node->right, cur_node->parent);
        Preorder_Dump(cur_node->left); 
    }
    else
    {
        printf("(");
        printf(PINK"<nil>"RESET);
        printf(")");
    }

    if (cur_node->right != NULL)
    {
        //printf(PINK "value = {%lg}, left_child = <%p>, right_child = <%p>, parent = <%p>\n" RESET,
        //cur_node->value, cur_node->left, cur_node->right, cur_node->parent);
        Preorder_Dump(cur_node->right);
    }
    else
    {
        printf("(");
        printf(PINK"<nil>"RESET);
        printf(")");
    }
    printf(")");
}

// void Inorder_Dump(struct Node* cur_node)
// {
//     printf(" value = {%lg}, left_ child = <%p>, right_child = <%p>, parent = <%p>\n",
//            cur_node->value,   cur_node->left,   cur_node->right,   cur_node->parent);

// }

void Postorder_Dump(struct Node* cur_node)
{
    printf("(");
    if(cur_node->left != NULL)
    {
        Postorder_Dump(cur_node->left);
    }
    printf("%s", cur_node->value);

    if(cur_node->right != NULL)
    {
        Postorder_Dump(cur_node->right);
    }
    printf(")");
}

void Check_Empty_Tree(struct Node* tree)
{
    if (tree == NULL)
    {
        printf("Tree is empty\n");
    }
    else
    {
        printf("Elements exist");
    }
}

void Tree_Clear(struct Node* node)
{
    if (node != NULL)
    {
        free(node->value);
        Tree_Clear(node->left);
        Tree_Clear(node->right);
        free(node);
    }
}

static void End_Graphviz(FILE* f)
{
    fprintf(f, "}\n");
}

static void Start_Graphviz(FILE* f)
{
    fprintf(f, "digraph structs {\n");
    fprintf(f, "    rankdir=HB;\n");
    fprintf(f, "    bgcolor = \"seagreen\";\n");
}

void Dump_OneChild_Nodes(struct Node* node)
{
    if (node == NULL)
        return;
    if (node -> left != 0 && node->right == 0)
    {
        printf("Elem%p {data= %s| ptr = %p | parent = %p |{left_child = %p | right_child = %p}\n",
                       node, node->value, node, node->parent, node->left, node->right);
    }
    if (node -> left == 0 && node->right != 0)
    {
        printf("Elem%p {data= %s| ptr = %p | parent = %p |{left_child = %p | right_child = %p}\n",
                       node, node->value, node, node->parent, node->left, node->right);
    }
    Dump_OneChild_Nodes(node->right);
    Dump_OneChild_Nodes(node->left);
}

int Max_Depth(struct Node* node)
{
    if (node == NULL)
    {
        return 0;
    }
    int r = Max_Depth(node->right);    
    int l = Max_Depth(node->left);

    return 1 + (l > r ? l : r);
}

int Min_Depth(struct Node* node)
{
    if (node == NULL){
        return 0;
    }
    //one child
    if (node->left == NULL)
        return 1 + Min_Depth(node->right);
    if (node->right == NULL)
        return 1 + Min_Depth(node->left);

    //two childs
    int l = Min_Depth(node->left);
    int r = Min_Depth(node->right);
    return 1 + (l < r ? l : r);
}