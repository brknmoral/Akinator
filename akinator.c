#include "tree.h"
#include "logs.h"

const int MAX_STRING_SIZE = 256;

enum Akinator_ERRORS
{
    AKINATOR_ERROR_FILEOPEN     = -7,
    AKINATOR_ERROR_COMMAND_TYPE = -11,
    AKINATOR_NO_SPACES          = -13,
    AKINATOR_ERROR_ZERO_PTR     = -23,
    AKINATOR_NO_SLASH_N         = -29,
};

struct Node* Parse_Node(FILE* f);
static int Del_SlashN  (char buffer[]);


int main(void)
{
    FILE* file = fopen("akinator.txt","r");
    
    Parse_Node(file);

    fclose(file);
}

struct Node* Parse_Node(FILE* f)
{
    if (f == NULL){MAKEPROBLEM(-EINVAL);}

    char buffer[MAX_STRING_SIZE];
    char type = ' ';

    if (fgets(buffer, sizeof(buffer), f) == NULL)
    {
        return NULL;
    }

    Del_SlashN(buffer);

    type = buffer[0];

    char* space_ptr = strchr(buffer, ' ');
    if (space_ptr == NULL){MAKEPROBLEM((struct Node*)AKINATOR_NO_SPACES, "Unable to find spaces");}

    char* text = space_ptr + 1;

    printf("<%s>\n", buffer);
    printf("{%c}\n", type);
    printf("<%s>\n", text);
    if (type == 'Q')
    {
        struct Node* node = Create_New_Node(text);
        printf("=====Node Info=====\n");
        printf("Node_data = {%s}\n", node->value);
        printf("===================\n");
        node->left  = Parse_Node(f);
        node->right = Parse_Node(f);
        printf("Node_left = <%p>, Node_right = <%p>\n", node->left, node->right);
        return node;
    }
    else if(type == 'A')
    {
        struct Node* node = Create_New_Node(text);
        printf("Type = A:  text = {%s}, node_ptr = <$p>\n", node->value, node);
        return node;
    }
    else
    {
        printf("type = %c\n", type);
        MAKEPROBLEM((struct Node*)AKINATOR_ERROR_COMMAND_TYPE);
    }

}

static int Del_SlashN(char buffer[])
{
    if (buffer == NULL){MAKEPROBLEM(AKINATOR_ERROR_ZERO_PTR);}

    for(int i = 0; buffer[i] != '\0'; i++)
        {
            //printf("<%c>\n", buffer[i]);
            if (buffer[i] == '\n')
            {
                //printf("!!!!\n");
                buffer[i] = '\0';
                break;
            }
        }
    return 0;
}