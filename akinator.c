#include "tree.h"
#include "logs.h"
#include <stdbool.h>

const int MAX_STRING_SIZE = 256;

enum Akinator_ERRORS
{
    AKINATOR_ERROR_FILEOPEN     = -7,
    AKINATOR_ERROR_COMMAND_TYPE = -11,
    AKINATOR_NO_SPACES          = -13,
    AKINATOR_ERROR_ZERO_PTR     = -23,
    AKINATOR_NO_SLASH_N         = -29,
    AKINATOR_ERROR_NO_COPY      = -31,
    AKINATOR_ERROR_IO           = -EIO,
};

struct Node* Parse_Node (FILE* f);
static int Del_SlashN   (char buffer[]);
char* Copy_String       (const char* text);
int Play                (struct Node* node);
static void Clear_Buffer();


int main(void)
{
    //log_init(0);
    
    FILE* file = fopen("akinator.txt","r");
    if (file == NULL)
    {
        MAKEPROBLEM(AKINATOR_ERROR_ZERO_PTR);
    }

    struct Node* root = Parse_Node(file);
    
    Play(root);
    Tree_Dump_Start(root);

    Tree_Clear(root);
    fclose(file);
}

struct Node* Parse_Node(FILE* f)
{
    if (f == NULL){WRITE_ERROR(-EINVAL);}

    char buffer[MAX_STRING_SIZE];
    char type = ' ';

    if (fgets(buffer, sizeof(buffer), f) == NULL)
    {
        return NULL;
    }

    Del_SlashN(buffer);

    type = buffer[0];
 
    char* space_ptr = strchr(buffer, ' ');
    if (space_ptr == NULL){WRITE_ERROR(AKINATOR_NO_SPACES, "Unable to find spaces");}

    const char* text = space_ptr + 1;


    char* copy_text = Copy_String(text);

    printf("Comming string:\n");
    printf("<%s>\n", buffer);
    printf(PINK"CHOOSE TYPE\n"RESET);
    //printf("{%c}\n", type);
    //printf("<%s>\n", text);
    if (type == 'Q')
    {
        struct Node* node = Create_New_Node(copy_text);
        printf(YELLOW"TYPE Q:\n"RESET);
        printf("command = %c\n", type);
        printf("str_text = {%s}\n", node->value);
        //printf("Node_left = <%p>, Node_right = <%p>\n", node->left, node->right);
        free(copy_text);
        node->left  = Parse_Node(f);
        node->right = Parse_Node(f);
        return node;
    }
    else if(type == 'A')
    {
        struct Node* node = Create_New_Node(copy_text);
        printf(BLUE"TYPE A:\n"RESET);
        printf("command = %c\n", type);
        printf("str_text = {%s}, node_ptr = <%p>\n", node->value, node);
        free(copy_text);
        return node;
    }
    else
    {
        printf("type = %c\n", type);
        free(copy_text);
        WRITE_ERROR(AKINATOR_ERROR_COMMAND_TYPE);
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

char* Copy_String(const char* text)
{
    if (text == NULL){WRITE_ERROR(AKINATOR_ERROR_ZERO_PTR);}

    size_t string_len = strlen(text);
    char* copy = (char*)calloc(1, string_len + 1);
    if (copy == NULL){WRITE_ERROR(AKINATOR_ERROR_ZERO_PTR);}

    void* tmp_ptr = mempcpy(copy, text, string_len);
    if (tmp_ptr == NULL){WRITE_ERROR(AKINATOR_ERROR_NO_COPY);}

    return copy;
}

int Play(struct Node* node)
{
    while (node != NULL)
    {
        node->on_path = 1;

        if(node->left == NULL && node->right == NULL)
        {
            printf("Answer is {"GREEN"%s"RESET"}\n", node->value);
            return 0;
        }
        printf("%s\n",node->value);

        char answer = ' ';
        printf("Your answer should be (y/n)\n");
        while (true)
        {
            int tmp = scanf("%c", &answer);
            Clear_Buffer();
            if (tmp != 1){MAKEPROBLEM(AKINATOR_ERROR_IO);}

            if      (answer == 'y'){node = node->left; break;}
            else if (answer == 'n'){node = node->right;break;}

            else
            {
                printf(RED"Wrong answer\n"RESET);
                printf("Try again");
            }
        }

    }
    return 0;
}

static void Clear_Buffer()
{
    int c = 0;
    do{
        c = getchar();
    }
    while (c != '\n' && c != EOF);
}