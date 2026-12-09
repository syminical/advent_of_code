/* Advent of Code 2026 Day 1 Part 1 by syminical */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_DS_IMPLEMENTATION
#include <stb_ds.h>



#define DEBUG false



struct hm_crate_count {
    char *key;
    size_t value;
};



bool
load_file_input (struct hm_crate_count **id_counts, char *file_path);

void
process_file_line (const char *line,
                   size_t length,
                   struct hm_crate_count **id_counts);

int
compare_count_ptrs (const void *a, const void *b);

bool
find_extremes (const struct hm_crate_count *id_counts);



int main(int argc, char *argv[])
{
    int exit_code = EXIT_SUCCESS;
    size_t i;

    struct hm_crate_count *id_counts;

    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    sh_new_arena(id_counts);
    if (!load_file_input(&id_counts, argv[1]))
    {
        exit_code = EXIT_FAILURE;
        goto PRE_EXIT_CLEANUP;
    }

    if (DEBUG)
    {
        printf("\ncounted:\n");
        for (i=0; i < shlen(id_counts); ++i)
            printf("%s: %zu\n", id_counts[i].key, id_counts[i].value);
    }

    if (!find_extremes(id_counts))
    {
        exit_code = EXIT_FAILURE;
        goto PRE_EXIT_CLEANUP;
    }



PRE_EXIT_CLEANUP:
    shfree(id_counts);


    return exit_code;
}



bool load_file_input (struct hm_crate_count **id_counts, char *file_path)
{

    bool exit_code = true;
    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;
    FILE *INF;

    INF = fopen(file_path, "r");
    if (INF == NULL)
    {
        perror(file_path);
        return false;
    }

    while ((length = getline(&line, &capacity, INF)) != -1)
    {
        process_file_line(line, (size_t)length, id_counts);
    }
    if (ferror(INF))
    {
        perror("couldn't read the file");
        exit_code = false;
    }

    free(line);
    fclose(INF);
    return exit_code;
}


void process_file_line(const char *line,
                       size_t length,
                       struct hm_crate_count **id_counts)
{
    size_t n = length;
    char id[length+1];

    if (length == 0)
        return;

    if (line[n-1] == '\n')
        --n;

    memcpy(id, line, n);
    id[n] = '\0';

    n = shget(*id_counts, id); // default is 0
    shput(*id_counts, id, n+1);

    if (DEBUG)
        printf(">%.*s<\n", (int)length-1, line);
}


// returns:
//  1: a < b
//  0: a = b
// -1: a > b
// flipping 1 and -1 reverses the order of the sorted items
int compare_count_ptrs (const void *a, const void *b)
{
    const struct hm_crate_count *left = *(struct hm_crate_count **)a;
    const struct hm_crate_count *right = *(struct hm_crate_count **)b;

    return (left->value < right->value) - (left->value > right->value);
}


bool find_extremes (const struct hm_crate_count *id_counts)
{
    size_t i;
    unsigned long answer;
    unsigned long hold3[3];
    size_t n_ids = shlen(id_counts);
    const struct hm_crate_count *view[n_ids];

    if (n_ids == 0)
    {
        fprintf(stderr, "couldn't find ids in the file\n");
        return false;
    }

    for (i=0; i < n_ids; ++i)
        view[i] = &id_counts[i];

    qsort(view, n_ids, sizeof view[0], compare_count_ptrs);

    if (DEBUG)
    {
        printf("\nsorted:\n");
        for (i=0; i < n_ids; ++i)
            printf("%s: %zu\n", view[i]->key, view[i]->value);
        putchar('\n');

        printf("most common ids:\n");
        printf("1st: %s\n", view[0]->key);
        printf("2nd: %s\n", view[1]->key);
        printf("3rd: %s\n", view[2]->key);
        putchar('\n');


        i = shlen(id_counts);
        printf("least common ids:\n");
        printf("1st: %s\n", view[i-1]->key);
        printf("2nd: %s\n", view[i-2]->key);
        printf("3rd: %s\n", view[i-3]->key);
        putchar('\n');
    }

    hold3[0] = strtoul(view[0]->key, NULL, 10);
    hold3[1] = strtoul(view[1]->key, NULL, 10);
    hold3[2] = strtoul(view[2]->key, NULL, 10);
    answer = hold3[0] * hold3[1] * hold3[2];
    printf("most common: %lu\n", answer);

    hold3[0] = strtoul(view[i-1]->key, NULL, 10);
    hold3[1] = strtoul(view[i-2]->key, NULL, 10);
    hold3[2] = strtoul(view[i-3]->key, NULL, 10);
    answer = hold3[0] * hold3[1] * hold3[2];
    printf("least common: %lu\n", answer);

    return true;
}
