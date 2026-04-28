#include "data.h"
#include <stdio.h>
#include <stdlib.h>

Dataset* dataset_create(int initial_capacity) {
    Dataset* ds = malloc(sizeof(Dataset));
    if (!ds) {
        fprintf(stderr, "ERROR: no memory for dataset\n");
        return NULL;
    }

    ds->candles = malloc(sizeof(Candle) * initial_capacity);
    if (!ds->candles) {
        free(ds);
        fprintf(stderr, "ERROR: no memory for candle array\n");
        return NULL;
    }

    ds->count    = 0;
    ds->capacity = initial_capacity;
    return ds;
}

void dataset_free(Dataset* ds) {
    if (!ds)
        return;
    free(ds->candles);
    free(ds);
}

int load_csv(Dataset* ds, const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("ERROR: cannot open: '%s'\n", filename);
        return -1;
    }

    char line[LINE_LEN];
    int first  = 1;  //Skip first line
    int loaded = 0;

    while (fgets(line, LINE_LEN, f)) {
        if (first) {
            first = 0;
            continue;
        }

        Candle* c = &ds->candles[ds->count];
        double adj_close;
        int parsed = sscanf(line, "\"%12[^\"]\", %lf, %lf, %lf, %lf, %lf, %ld", c->date, &c->open,
                            &c->high, &c->low, &c->close, &adj_close, &c->volume);
        if (parsed < 6) {
            continue;
        }

        ds->count++;
        loaded++;
    }

    fclose(f);
    printf("[DATA] Loaded %d candles from '%s'\n", loaded, filename);
    return loaded;
}

void generate_sim_data() {}

void print_candles() {}