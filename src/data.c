#include <stdio.h>
#include <stdlib.h>
#include "data.h"

#define ANSI_COLOR_RED   "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_BLUE  "\x1b[34m"
#define ANSI_COLOR_RESET "\x1b[0m"

static int dataset_grow(Dataset* ds) {
  int new_cap = ds->capacity * 2;
  Candle* tmp = realloc(ds->candles, sizeof(Candle) * new_cap);
  if (!tmp) {
    fprintf(stderr, "ERROR: realloc failed\n");
    return -1;
  }
  ds->candles  = tmp;
  ds->capacity = new_cap;
  return 0;
}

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

    if (ds->count >= ds->capacity) {
      if (dataset_grow(ds) < 0)
        break;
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

void generate_sim_data() {}  //TODO

void print_candles(Dataset* ds, int n) {
  if (!ds || ds->count == 0) {
    printf("[DATA] Empty dataset\n");
    return;
  }

  int limit = (n < ds->count) ? n : ds->count;

  for (int i = 0; i < limit; i++) {
    printf(ANSI_COLOR_BLUE "%-12s" ANSI_COLOR_RESET " | ", ds->candles[i].date);
    printf(ANSI_COLOR_GREEN "O" ANSI_COLOR_RESET " %9.2lf | ", ds->candles[i].open);
    printf(ANSI_COLOR_GREEN "H" ANSI_COLOR_RESET " %9.2lf | ", ds->candles[i].high);
    printf(ANSI_COLOR_GREEN "L" ANSI_COLOR_RESET " %9.2lf | ", ds->candles[i].low);
    printf(ANSI_COLOR_GREEN "C" ANSI_COLOR_RESET " %9.2lf | ", ds->candles[i].close);
    printf(ANSI_COLOR_RED "V" ANSI_COLOR_RESET " %12ld\n", ds->candles[i].volume);
  }
}

void dataset_print_summary(Dataset* ds) {
  if (!ds || ds->count == 0) {
    printf("[DATA] Empty dataset\n");
    return;
  }

  double min_price = ds->candles[0].low;
  double max_price = ds->candles[0].high;

  for (int i = 0; i < ds->count; i++) {
    if (ds->candles[i].low < min_price)
      min_price = ds->candles[i].low;
    if (ds->candles[i].high > max_price)
      max_price = ds->candles[i].high;
  }

  printf("DATASET SUMMARY\n");
  printf("Candles:   %d\n", ds->count);
  printf("From:      %s\n", ds->candles[ds->count - 1].date);
  printf("Until:     %s\n", ds->candles[0].date);
  printf("Min price: %.2f\n", min_price);
  printf("Max price: %.2f\n", max_price);
}