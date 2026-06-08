#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD 45 // LONGEST STRING IS 45 LETTERS
#define HASH_SIZE 11 // from 0-9 and one extra for large values the compiler cant compute

typedef struct AVLnode *AVLNode;

struct AVLnode
{
    char data[MAX_WORD];
    int freq;
    AVLNode Left;
    AVLNode Right;
    int Height; // Balance information
};

struct hashnode;
typedef struct hashnode* hptr;

typedef struct hashnode
{
    char data[MAX_WORD];
    int freq;
    hptr next;
    hptr rear;
} hashnode;

AVLNode MakeEmpty(AVLNode T);
AVLNode Find(char *X, AVLNode T);
AVLNode FindMin(AVLNode T);
AVLNode FindMax(AVLNode T);
int Height(AVLNode P);
int Max(int Lhs, int Rhs);
AVLNode SingleRotateWithLeft(AVLNode K2);
AVLNode SingleRotateWithRight(AVLNode K1);
AVLNode DoubleRotateWithLeft(AVLNode K3);
AVLNode DoubleRotateWithRight(AVLNode K1);
AVLNode insert(char* data, AVLNode T);
AVLNode Delete(char *X, AVLNode T);
void PrintInOrder(AVLNode T);
void printmenu();
void convertcase(char *string);
AVLNode createAVL(AVLNode tree, char arr[][500], int nlines, int *wordcount, char* modified);
void removenewline(char* s);
int hashvaluestring(char *key);
int hash1(int hashvaluestring, int hashsize);
int indexHash(char *data);
hptr createHashNode(char *data, int freq);
void initializetable(hptr hashtable[]);
hptr findByName(hptr hashtablehead, char *data);
void deleteHash(hptr head, char* data);
hptr insertLastWFreq(hptr head, char* data, int freq);
void createHashTable(hptr hashtable[], char* data, int freq);
void traverseInsert(hptr hashtable[], AVLNode tree);
void insertIntoTable(hptr hashtable[], char* data);
void deleteFromTable(hptr hashtable[], char* data);
void searchHash(hptr hashtable[], char* data);
void tableAnalysis(hptr hashtable[], int wordcount);
void wordsMorethenThreshold(hptr hashtable[], int threshold);
void ignoreNonAlphabatical(char *original, char* modified);

int main()
{
    AVLNode tree = NULL;
    hptr hashtable[HASH_SIZE];
    int op;
    int nlines = 0; // to store # of lines
    char word[MAX_WORD];
    char modified[MAX_WORD];
    char filearr[100][500];
    FILE* input;
    int initialwords = 0; // to know the initial words number size

    tree = MakeEmpty(tree);

    do {
        printmenu();
        printf("\n\n");
        printf("please enter your operation choice: ");
        scanf("%d", &op);

        switch (op)
        {
            case 1:
                input = fopen("input.txt", "r");
                if (input == NULL) {
                    printf("there has been a problem in opening the file");
                    break;
                }

                while (nlines < 100 && fgets(filearr[nlines], 500, input) != NULL)
                {
                    nlines++;
                }

                fclose(input);
                printf("\ninput file loaded!\n");
                printf("\n\n");
                break;

            case 2:
                if (tree != NULL)
                {
                    printf("tree already exists chose op 3 to insert!\n");
                    break;
                }

                if (nlines == 0)
                {
                    printf("input file wasn't loaded or empty try again!\n\n");
                    break;
                }

                tree = createAVL(tree, filearr, nlines, &initialwords, modified);
                printf("AVL tree created !\n");
                printf("\n\n");
                break;

            case 3:
                if (nlines == 0)
                {
                    printf("\n the file wasnt loaded yet or empty!\n\n");
                    break;
                }

                printf("please enter the word to insert: ");
                scanf("%s", word);
                convertcase(word);
                tree = insert(word, tree);
                printf("word %s has been inserted  or incremented successfully!\n", word);
                printf("\n");
                break;

            case 4:
                if (nlines == 0)
                {
                    printf("\n the file wasnt loaded yet or empty!\n\n");
                    break;
                }

                printf("please enter the word to delete: ");
                scanf("%s", word);
                convertcase(word);

                if (Find(word, tree) == NULL) {
                    printf("word '%s' was not found in the avl tree.\n", word);
                } else {
                    tree = Delete(word, tree);
                    printf("word '%s' has been deleted successfully!\n", word);
                }

                printf("\n\n");
                break;

            case 5:
                if (nlines == 0)
                {
                    printf("\n the file wasnt loaded yet or empty!\n\n");
                    break;
                }

                PrintInOrder(tree);
                printf("\n\n");
                break;

            case 6:
                if (nlines == 0)
                {
                    printf("\n the file wasnt loaded yet or empty!\n\n");
                    break;
                }

                initializetable(hashtable);
                traverseInsert(hashtable, tree);
                printf("hash table created!\n");
                printf("\n\n");
                break;

            case 7:
                if (nlines == 0)
                {
                    printf("\n the file wasnt loaded yet or empty!\n\n");
                    break;
                }

                printf("please enter the word to insert: ");
                scanf("%s", word);
                getchar();
                convertcase(word);
                insertIntoTable(hashtable, word);
                printf("\n\n");
                break;

            case 8:
                if (nlines == 0)
                {
                    printf("\n the file wasnt loaded yet or empty!\n\n");
                    break;
                }

                printf("please enter the word to delete: ");
                scanf("%s", word);
                getchar();
                convertcase(word);
                deleteFromTable(hashtable, word);
                printf("\n\n");
                break;

            case 9:
                if (nlines == 0)
                {
                    printf("\n the file wasnt loaded yet or empty!\n\n");
                    break;
                }

                printf("please enter the word to search for: ");
                scanf("%s", word);
                convertcase(word);
                searchHash(hashtable, word);
                printf("\n\n");
                break;

            case 10:
                if (nlines == 0)
                {
                    printf("\n the file wasnt loaded yet or empty!\n\n");
                    break;
                }

                printf("Analysis for current table data\n");
                int threshold;
                printf("please enter value of threshold:");
                scanf("%d", &threshold);
                printf("\nAnalysis for current table data\n");
                tableAnalysis(hashtable, initialwords);
                wordsMorethenThreshold(hashtable, threshold);
                printf("\n\n");
                break;

            case 11:
                printf("thank you for using my program\n");
                printf("\n\n");
                break;

            default:
                printf("invalid operation! try again\n");
                printf("\n\n");
                break;
        }
    } while (op != 11);

    tree = MakeEmpty(tree);

    return 0;
}

AVLNode MakeEmpty(AVLNode T)
{
    if (T != NULL)
    {
        MakeEmpty(T->Left);
        MakeEmpty(T->Right);
        free(T);
    }

    return NULL;
}

AVLNode Find(char* s, AVLNode T)
{
    if (T == NULL)
    {
        return NULL;
    }

    int check = strcmp(s, T->data);

    if (check < 0)
        return Find(s, T->Left);
    else if (check > 0)
        return Find(s, T->Right);
    else
        return T;
}

AVLNode FindMin(AVLNode T)
{
    if (T == NULL) {
        printf("tree is non existant!\n");
        return NULL;
    } else if (T->Left == NULL) {
        return T;
    } else {
        return FindMin(T->Left);
    }
}

AVLNode FindMax(AVLNode T)
{
    if (T == NULL)
    {
        printf("tree is non existant!\n");
    }

    if (T != NULL)
        while (T->Right != NULL)
            T = T->Right;

    return T;
}

int Height(AVLNode P)
{
    if (P == NULL)
        return -1;
    else
        return P->Height;
}

int Max(int Lhs, int Rhs)
{
    return Lhs > Rhs ? Lhs : Rhs; // this function returns the max of 2 integers sent in the args
}

AVLNode SingleRotateWithLeft(AVLNode K2)
{
    if (K2 == NULL)
    {
        printf("tree is non existant!\n");
    }

    AVLNode K1;

    K1 = K2->Left;
    K2->Left = K1->Right; // if k1 has a right it will become k2's left
    K1->Right = K2; // k1 (the middle node) is now the root with k2 in it's right

    K2->Height = Max(Height(K2->Left), Height(K2->Right)) + 1;
    K1->Height = Max(Height(K1->Left), K2->Height) + 1;

    return K1;  /* New root */
}

AVLNode SingleRotateWithRight(AVLNode K1)
{
    if (K1 == NULL)
    {
        printf("tree is non existant!\n");
    }

    AVLNode K2;

    K2 = K1->Right;
    K1->Right = K2->Left;
    K2->Left = K1;

    K1->Height = Max(Height(K1->Left), Height(K1->Right)) + 1;
    K2->Height = Max(Height(K2->Right), K1->Height) + 1;

    return K2;  /* New root */
}

AVLNode DoubleRotateWithLeft(AVLNode K3)
{
    if (K3 == NULL)
    {
        printf("tree is non existant!\n");
    }

    K3->Left = SingleRotateWithRight(K3->Left); // as if we are doing a sigle rotation to the left between the middle and last

    return SingleRotateWithLeft(K3); // after the last func call the tree is now needed of single rotation to the right
}

AVLNode DoubleRotateWithRight(AVLNode K1)
{
    if (K1 == NULL)
    {
        printf("tree is non existant!\n");
    }

    K1->Right = SingleRotateWithLeft(K1->Right);

    return SingleRotateWithRight(K1);
}

AVLNode createNode(char* data)
{
    AVLNode node = (AVLNode)malloc(sizeof(struct AVLnode));

    if (node == NULL)
    {
        printf("out of space!\n");
        return node;
    }

    strcpy(node->data, data);
    node->freq = 1;
    node->Left = NULL;
    node->Right = NULL;
    node->Height = 0;

    return node;
}

AVLNode insert(char* data, AVLNode T)
{
    if (T == NULL) {
        T = createNode(data);

        if (T == NULL)
            return NULL;

    } else if (strcmp(data, T->data) < 0) {
        T->Left = insert(data, T->Left);

        if (Height(T->Left) - Height(T->Right) == 2) {
            if (strcmp(data, T->Left->data) < 0)
                T = SingleRotateWithLeft(T);
            else
                T = DoubleRotateWithLeft(T);
        }

    } else if (strcmp(data, T->data) > 0) {
        T->Right = insert(data, T->Right);

        if (Height(T->Right) - Height(T->Left) == 2) {
            if (strcmp(data, T->Right->data) > 0)
                T = SingleRotateWithRight(T);
            else
                T = DoubleRotateWithRight(T);
        }

    } else {
        T->freq++;
    }

    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;

    return T;
}

void PrintInOrder(AVLNode t)
{
    if (t != NULL)
    {
        PrintInOrder(t->Left);
        printf("%s: %d\n", t->data, t->freq);
        PrintInOrder(t->Right);
    }
}

void printmenu()
{
    printf("1. Load data from the file.\n"
           "2. Create the AVL tree.\n"
           "3. Insert a word to the AVL tree.\n"
           "4. Delete a word from the AVL tree.\n"
           "5. Print the words as sorted in the AVL tree.\n"
           "6. Create the Hash Table.\n"
           "7. Insert a word to the Hash table.\n"
           "8. Delete a word from the hash table.\n"
           "9. Search for a word in the hash table and print its frequency.\n"
           "10. Print words statistics.\n"
           "11. Exit the application.\n");
}

AVLNode Delete(char *X, AVLNode T)
{
    AVLNode temp;

    if (T == NULL)
    {
        printf("element not found\n");
        return NULL;
    }
    else if (strcmp(X, T->data) < 0)
    {
        T->Left = Delete(X, T->Left);
    }
    else if (strcmp(X, T->data) > 0)
    {
        T->Right = Delete(X, T->Right);
    }
    else
    {
        if (T->Left && T->Right) { // if the node to be deleted has 2 children
            temp = FindMin(T->Right);
            strcpy(T->data, temp->data);
            T->freq = temp->freq;
            T->Right = Delete(temp->data, T->Right);
        }
        else {
            temp = T;

            if (T->Left == NULL) { // if the node to be deleted has 1 or zer0
                T = T->Right;
            } else if (T->Right == NULL)
            {
                T = T->Left;
            }

            free(temp);
        }
    }

    if (T == NULL) {
        return T;
    }

    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;

    if (Height(T->Left) - Height(T->Right) == 2) {
        if (Height(T->Left->Left) >= Height(T->Left->Right)) {
            T = SingleRotateWithLeft(T);
        } else {
            T = DoubleRotateWithLeft(T);
        }
    } else if (Height(T->Right) - Height(T->Left) == 2) {
        if (Height(T->Right->Right) >= Height(T->Right->Left)) {
            T = SingleRotateWithRight(T);
        } else {
            T = DoubleRotateWithRight(T);
        }
    }

    return T;
}

void convertcase(char *string)
{
    for (int i = 0; i < strlen(string); i++)
    {
        string[i] = tolower(string[i]);
    }
}

AVLNode createAVL(AVLNode tree, char arr[][500], int nlines, int *wordcount, char* modified)
{
    int x = 0;

    if (tree != NULL)
    {
        printf("AVL tree already created,inserting the words to the tree...\n");
    }

    for (int i = 0; i < nlines; i++)
    {
        char *string = strtok(arr[i], " ");

        while (string != NULL)
        {
            x++;

            ignoreNonAlphabatical(string, modified);
            convertcase(modified);
            removenewline(modified);
            tree = insert(modified, tree);
            string = strtok(NULL, " ");
        }
    }

    *wordcount = x;

    return tree;
}

void removenewline(char* s)
{
    int length = strlen(s);

    if (length > 0 && s[length - 1] == '\n') {
        s[length - 1] = '\0';
    }
}

int hashvaluestring(char *key)
{
    int hashValue = 0;

    while (*key != '\0') {
        hashValue = (hashValue << 5) + *key++;
    }

    return hashValue;
}

int hash1(int hashvaluestring, int hashsize)
{
    return hashvaluestring % hashsize;
}

int indexHash(char *data)
{
    int hashvalue = hashvaluestring(data);
    int index = hash1(hashvalue, HASH_SIZE - 1);

    if (hashvalue < 0)
    {
        index = HASH_SIZE - 1;
    }

    return index;
}

hptr createHashNode(char *data, int freq)
{
    hptr newnode = (hptr)malloc(sizeof(hashnode));

    if (newnode == NULL)
    {
        printf("no enough space!");
        return NULL;
    }

    strcpy(newnode->data, data);
    newnode->freq = freq;
    newnode->next = NULL;
    newnode->rear = NULL;

    return newnode;
}

void initializetable(hptr hashtable[])
{
    for (int i = 0; i < 11; i++)
    {
        hashtable[i] = createHashNode("", -1);
        hashtable[i]->next = hashtable[i];
        hashtable[i]->rear = hashtable[i];
    }
}

hptr findByName(hptr hashtablehead, char *data)
{
    hptr current = hashtablehead->next;

    while (current != hashtablehead)
    {
        // loop until dummy head again
        if (strcmp(current->data, data) == 0) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

void deleteHash(hptr head, char* data)
{
    hptr current = head->next;

    while (current != head)
    {
        if (strcmp(current->data, data) == 0)
        {
            current->rear->next = current->next;

            if (current->next != head)
            {
                current->next->rear = current->rear;
            }
            else
            {
                head->rear = current->rear;
            }

            free(current);
            printf("the word %s has been deleted from the list!", data);
            return;
        }

        current = current->next;
    }

    printf("the word %s was not found", data);
    return;
}

hptr insertLastWFreq(hptr head, char* data, int freq)
{
    hptr newnode = createHashNode(data, freq);

    if (newnode == NULL)
    {
        return head;
    }

    if (head->next == head)
    {
        head->next = newnode;
        newnode->rear = head;
    }
    else
    {
        head->rear->next = newnode;
        newnode->rear = head->rear;
    }

    head->rear = newnode;
    newnode->next = head;

    return head;
}

void createHashTable(hptr hashtable[], char* data, int freq)
{
    int index = indexHash(data);

    hashtable[index] = insertLastWFreq(hashtable[index], data, freq);
}

void traverseInsert(hptr hashtable[], AVLNode tree)
{
    if (tree != NULL)
    {
        traverseInsert(hashtable, tree->Left);
        createHashTable(hashtable, tree->data, tree->freq);
        traverseInsert(hashtable, tree->Right);
    }
}

void insertIntoTable(hptr hashtable[], char* data)
{
    int index = indexHash(data);

    hptr check = findByName(hashtable[index], data);

    if (check != NULL)
    {
        check->freq++;
    }
    else
    {
        hashtable[index] = insertLastWFreq(hashtable[index], data, 1);
    }

    printf("word %s was inserted or incremented successfully!\n", data);
}

void deleteFromTable(hptr hashtable[], char* data)
{
    int index = indexHash(data);

    deleteHash(hashtable[index], data);
}

void searchHash(hptr hashtable[], char* data)
{
    int index = indexHash(data);
    hptr find = findByName(hashtable[index], data);

    if (find != NULL)
    {
        printf("word %s found in the hash table with frequency %d\n", data, find->freq);
    }
    else
    {
        printf("word %s not found in the hash table\n", data);
    }
}

void tableAnalysis(hptr hashtable[], int wordcount)
{
    int uniquewords = 0;
    int maxfreq = 0; // the max frequency of a word
    char maxfreqwords[wordcount][MAX_WORD]; // the word or words with maximum frequency
    int maxfreqc = 0; // counter for how many words have the same max freq

    for (int i = 0; i < HASH_SIZE; i++)
    {
        hptr current = hashtable[i]->next;
        hptr head = hashtable[i]; // in each iteration the head must change

        while (current != head)
        {
            if (current->freq == 1)
            {
                uniquewords++;
            }

            if (current->freq > maxfreq)
            {
                maxfreq = current->freq;
                maxfreqc = 0; // this is new max freq word so reset counter
                strcpy(maxfreqwords[maxfreqc], current->data);
                maxfreqc++;
            }
            else if (current->freq == maxfreq)
            {
                strcpy(maxfreqwords[maxfreqc], current->data);
                maxfreqc++;
            }

            current = current->next;
        }
    }

    printf("\n\n");
    printf("the number of unique words is:%d\n", uniquewords);

    if (maxfreqc == 1)
    {
        printf("the word with most frequency is '%s' with frequency of :%d\n", maxfreqwords[0], maxfreq);
    }
    else
    {
        printf("the most freq words with the max frequency of %d are:\n", maxfreq);

        for (int i = 0; i < maxfreqc; i++) {
            printf("'%s'\n", maxfreqwords[i]);
        }
    }
}

void wordsMorethenThreshold(hptr hashtable[], int threshold)
{
    printf("the words repeated more then %d times are:", threshold);

    for (int i = 0; i < HASH_SIZE; i++)
    {
        hptr current = hashtable[i]->next;
        hptr head = hashtable[i];

        while (current != head)
        {
            if (current->freq > threshold)
            {
                printf("%s - ", current->data);
            }

            current = current->next;
        }
    }
}

void ignoreNonAlphabatical(char *original, char* modified)
{
    convertcase(original);

    int j = 0;

    for (int i = 0; i < strlen(original); i++)
    {
        char check = original[i];

        if (check >= 'a' && check <= 'z')
        {
            modified[j] = check;
            j++;
        }
    }

    modified[j] = '\0';
}

