#include <stdio.h>
#include <stdlib.h>
#include "stdl.h"

/* int main(int argc, char **argv){
    
    if(argc < 2)
    {
        printf("Need to pass at least one argument of type string\n");
        return 1;
    }

    char *to_parse = argv[1];
    size_t res = stdl_strlen(to_parse);

} */

/* 
 * make a get SString struct which passes a string 
 * and returns a struct (fills all the fields) 
*/


/*
 * pass a string as a parameter 
 * 
 * return length of string using null terminator
 * as end of string
 *
*/
size_t s_strlen(char *string)
{

    size_t c = 0;

    while(string[c] != '\0')
    {
        c++;
    }
    
    return c;
}

/* 
 * prints each character 
 * in 'c' mode -> ascii character
 * in 'i' mode, the integer representation of each character
 * in 'a' mode, prints both integer and ascii representation
 *
*/ 
void s_print_chars(char *string, char mode)
{
    size_t c;

    switch(mode)
    {
        case 'c':
            for(c = 0; string[c] != '\0'; c++)
            {
                printf("%c\n", string[c]);
            }
            break;
        case 'a':
            for(c = 0; string[c] != '\0'; c++)
            {
                printf("%c %d\n", string[c], string[c]);
            } 
            break;
        case 'i':
            for(c = 0; string[c] != '\0'; c++)
            {
                printf("%d\n", string[c]);
            } 
            break;
        default:
            for(c = 0; string[c] != '\0'; c++)
            {
                printf("%c\n", string[c]);
            }
            break;

    }

}

/* 
 * divides a string into 'tokens', essentially splitting it by a delimiter 'del'
 *
 * returns number of tokens found
 *
 */
size_t s_get_word_count_by_delimiter(char *string, char del)
{
    size_t c;
    size_t n_tokens = 0;
    
    for(c = 0; string[c] != '\0'; c++)
    {
        if (string[c] == del || string[c] == '\0')
        {
            n_tokens++;
        }
    }
    n_tokens++;

    return n_tokens;

}

/* 
 * returns an array of s->n_tokens of 100 char strings char (*tokens)[100]
 * each token is null terminated before being returned
 * assumes you're going to use a SString struct
 *
 * Takes an SString pointer and delimiter as parameters
 *
 * if you remove the struct pointer and just pass
 * a string it works as well, just testing if it may be useful
 *
*/

char (*s_split(char *string, char del))[100]
{
    size_t c = 0; // total char index
    size_t t = 0; // token count
    size_t j = 0; // individual token count
    
    size_t n_tokens = s_get_word_count_by_delimiter(string, del);

    char (*tokens)[100];
    tokens = malloc(n_tokens * sizeof(*tokens)); // allocate size of what tokens points to * n_tokens
    if(tokens == NULL)
    {
        printf("Allocation of memory failed\n");
        return NULL;
    } 

    for(c = 0, t = 0; string[c] != '\0' && t < n_tokens; t++) // store tokens until null terminator
    {   
        for(j = 0; string[c] != del && string[c] != '\0'; j++, c++)
        {
            tokens[t][j] = string[c];
        }
        tokens[t][j] = '\0';
        c++;
        printf("%s\n", tokens[t]);
    }
    return tokens;
}
/*
 * takes a string `string` and checks if ends with string
 * `end` by returning a boolean 1 if true or 0 if false
 *
*/
int s_ends_with(char *string, char *end)
{
    size_t c = s_strlen(string);
    size_t e = s_strlen(end);
    int ends_with = TRUE;

    while( e > 0 && c > 0)
    {
        if(string[c - 1] != end[e - 1])
        {
            ends_with = FALSE;
            break;
        }
        e--;
        c--;
    }
    return ends_with;
}
void s_strcopy(char *des, char *orig, size_t n_bytes)
{   
    size_t c;
    for(c = 0; c < n_bytes; c++)
    {
        des[c] = orig[c];
    }
    des[c] = '\0';
}




/* ----------- string view functions ---------- */

StringView s_sv(char *cstring)
{
    StringView sv = {
        cstring,
        s_strlen(cstring)
    };
    return sv;
}

/* rememeber to free allocated string */
char *s_sv_to_cstring(StringView *sv)
{
    char *cstr = malloc(sv->count * sizeof(*cstr) + 1);
    s_strcopy(cstr, sv->data, sv->count);
    cstr[sv->count] = '\0';
    return cstr;
}

void s_sv_chop_left(StringView *sv, size_t n)
{
   
    if(n > sv->count)
    {
        n = sv->count;
    } 

    sv->data += n;
    sv->count -= n;

}

void s_sv_chop_right(StringView *sv, size_t n)
{
    if(n > sv->count)
    {
        n = sv->count;
    } 

    sv->count -= n;

}

void s_sv_trim_left(StringView *sv){
    
    while(sv->count > 0 && sv->data[0] == ' ')
    {
        s_sv_chop_left(sv, 1);
    }
} 

void s_sv_trim_right(StringView *sv){
    
    while(sv->count > 0 && sv->data[sv->count - 1] == ' ')
    {
        s_sv_chop_right(sv, 1);
    }
} 

void s_sv_trim_all(StringView *sv)
{
    s_sv_trim_left(sv);
    s_sv_trim_right(sv);
}

void s_sv_trim_left_by_delimiter(StringView *sv, char del)
{
   while(sv->count > 0 && sv->data[0] == del)
   {
        s_sv_chop_left(sv, 1);
   } 

}

void s_sv_trim_right_by_delimiter(StringView *sv, char del)
{
   while(sv->count > 0 && sv->data[sv->count - 1] == del)
   {
        s_sv_chop_right(sv, 1);
   } 

}
void s_sv_trim_all_by_delimiter(StringView *sv, char del)
{
    s_sv_trim_left_by_delimiter(sv, del);
    s_sv_trim_right_by_delimiter(sv, del);
}

StringView s_sv_split_by_delimiter(StringView *sv, char del)
{
    size_t c = 0;
    while(c < sv-> count && sv->data[c] != del)
    {
        c++;
    }
    if(c < sv->count)
    {
        StringView result = {
            sv->data,
            c
        };
        s_sv_chop_left(sv, c + 1);
        return result;
    }
    StringView result = *sv;
    s_sv_chop_left(sv, sv->count);
    return result;

}

size_t s_sv_get_word_count(StringView *sv)
{
    size_t c = 0;
    size_t n = 0;

    while(c < sv->count)
    {
        if(sv->data[c] == ' ')
        {
            n += 1;
        }
        c++;
    }
    return n + 1;
}

bool s_sv_ends_with(StringView *sv, char *end)
{
    size_t e = s_strlen(end);
    size_t s = sv->count;
    bool ends_with = TRUE;

    while(e > 0)
    {
        if(end[e - 1] != sv->data[s -1])
        {
            ends_with = FALSE;
            break;
        }
        e--;
        s--;
    }
    return ends_with;
}

bool s_sv_cmp(StringView *a, StringView *b)
{
    if(a->count != b->count)
    {
        return FALSE;
    }

    size_t c = 0;
    while(c < a->count)
    {   
        if(a->data[c] != b->data[c])
        {
            return FALSE;
        }
        c++;
    }
    return TRUE;
}
bool s_sv_contains(StringView *sv, char c)
{
    size_t i = 0;
    bool found_it = FALSE;
    while(i < sv->count)
    {
        if(sv->data[i] == c)
        {
            found_it = TRUE;
            break;
        }
    }
    return found_it;
}
