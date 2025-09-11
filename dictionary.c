// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dictionary.h"

// TODO: Choose number of buckets in hash table
const unsigned int N = 27;

// Represents a node in a hash table
typedef struct trie
{
    struct trie *table[N];
    bool isword;
} trie;


// Root Trie
trie *root = NULL;

unsigned dictsize = 0;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // check if trie is empty and get out fast
    if (root == NULL)
    {
        printf("Dictionary not found.");
        return false;
    }

    // initialise the pointer to the trie
    trie *tmp = root;

    // open up the word so that it goes through the trie
    for (int i = 0; word[i] != '\0'; i++)
    {
        // map all the characters to their hash values
        int placer = hash(word[i]);

        // if the character is not known to the hash, the word is invalid
        if (placer < 0 || placer >= N)
        {
            return false;
        }

        // if there is nothing in that array node, that is not a valid word as per load
        if (tmp->table[placer] == NULL)
        {
            return false;
        }

        // continue down the path if another node lives there
        tmp = tmp->table[placer];
    }

    // when the for loop finishes running, return the bool bucket's contents
    return tmp->isword;
}

// Hashes word to a number
int hash(char c)
{
    // account for aprostrophe's
    if (c == '\'')
    {
        return 26;
    }

    else if ((c >= 'A' && c <= 'Z')||(c >= 'a' && c <= 'z'))
    {
        return (tolower((unsigned char)c) - 'a');
    }

    else
    {
        return (-1);
    }
}


// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // allocate memory for the root
    root = calloc(1, sizeof(trie)); // used calloc so that the arrays are zero indexed
    if(!root)
    {
        printf("Not enough memory to load.");
        return false;
    }


    // Open the dictionary file
    FILE *source = fopen(dictionary, "r");
    if(!source)
    {
        printf("Could not load dictionary.");
        return false;
    }

    // Read each word in the file
    // create buffer for reading
    char buffer[LENGTH + 1];

    while(fscanf(source, "%45s", buffer) == 1)  // the %45s prevents buffer overflow because LENGTH:45
    {
        trie *tmp = root; //temporary pointer pointing at the same node as root

        // Add each word to the hash table
        for (int i = 0; buffer[i] != '\0'; i++)
        {
            int placer = hash(buffer[i]); //change every character in the word to 0 - 27, or -1 depending

            if (placer < 0 || placer > N) // unexpected char in the word
            {
                fclose(source);
                return false;
            }

            if (tmp->table[placer] == NULL) // if you are at the end of the current table
            {
                tmp->table[placer] = calloc(1, sizeof(trie)); // create a new node there
                if(!(tmp->table[placer])) // check if creation of new node was successful
                {
                    printf("Not enough memory to load the dictionary.");
                    fclose(source);
                    return false;
                }
            }
            // continue building
            tmp = tmp->table[placer];
        }
        // track when each word is completed and mark at the node
        if (tmp->isword == false)
        {
            tmp->isword = true; // change the bool node to indicate that a valid word ends there
            dictsize++; // keep track of how many words have been loaded into the trie
        }
    }

    // Close the file
    fclose(source);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // dictsize keeps track of the words loaded in the trie
    return dictsize;
}

// recursive function to free the nodes
static void untrie(trie *tmp)     // googled use of static. Used here to silence the compiler since untrie is a new function
{
    if (tmp == NULL) // if the root node is empty
    {
        return; // then the trie is already empty, or leaked somewhere, but either way it's unloaded
    }

    for (int i = 0; i < N; i++)
    {
        untrie(tmp->table[i]); // recursively find nodes with data and free them
    }
    free(tmp); // where the freeing actually happens
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    untrie(root); // call the recurssive function to do all the help
    root = NULL; // put the final touches on the work like the boss
    return true; // hand in the paperwork and take all the credit
}

