#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "colors.h"
#include "rsi.h"

RSISeries* rsi_calculate(const Dataset* ds, int period) {
  if (!ds || ds->count < period + 1) {
    fprintf(stderr, "ERROR: insufficent data to calculate rsi (you need >%d candles)", period);
    return NULL;
  }

  RSISeries* rsi = malloc(sizeof(RSISeries));
  if (!rsi) {
    return NULL;
  }

  rsi->values = malloc(sizeof(double) * ds->count);
  if (!rsi->values) {
    free(rsi);
    return NULL;
  }

  rsi->count  = ds->count;
  rsi->period = period;

  for (int i = 0; i < ds->count; i++) {
    rsi->values[i] = -1.0;
  }

  double* gain = malloc(sizeof(double) * ds->count);
  double* loss = malloc(sizeof(double) * ds->count);
  if (!gain || !loss) {
    free(gain);
    free(loss);
    rsi_free(rsi);
    return NULL;
  }

  gain[ds->count - 1] = 0.0;
  loss[ds->count - 1] = 0.0;

  for (int i = ds->count - 2; i > 0; i--) {
    double delta = ds->candles[i].close - ds->candles[i + 1].close;
    if (delta > 0.0) {
      gain[i] = delta;
      loss[i] = 0.0;
    } else {
      gain[i] = 0.0;
      loss[i] = -delta;
    }
  }

  double avg_gain = 0.0;
  double avg_loss = 0.0;

  for (int i = 1; i <= period; i++) {
    avg_gain += gain[i];
    avg_loss += loss[i];
  }
  avg_gain /= period;
  avg_loss /= period;

  if (avg_loss == 0.0) {
    rsi->values[ds->count - 1 - period] = 100.0;
  } else {
    double rs                           = avg_gain / avg_loss;
    rsi->values[ds->count - 1 - period] = 100.0 - (100.0 / (1.0 + rs));
  }

  for (int i = ds->count - 2 - period; i >= 0; i--) {
    avg_gain = (avg_gain * (period - 1) + gain[i]) / period;
    avg_loss = (avg_loss * (period - 1) + loss[i]) / period;

    if (avg_loss == 0.0) {
      rsi->values[i] = 100.0;
    } else {
      double rs      = avg_gain / avg_loss;
      rsi->values[i] = 100.0 - (100.0 / (1.0 + rs));
    }
  }

  free(gain);
  free(loss);

  printf("[RSI] Calculated with period %d out of %d candles\n", period, ds->count);
  return rsi;
}

void rsi_free(RSISeries* rsi) {
  if (!rsi)
    return;
  free(rsi->values);
  free(rsi);
}
void rsi_print(const RSISeries* rsi, const Dataset* ds, int n) {
  if (!rsi || !ds) {
    printf("[RSI] Empty dataset\n");
    return;
  }
  int limit = (n < ds->count) ? n : ds->count;

  for (int i = 0; i < limit; i++) {
    if (rsi->values[i] < 0)
      continue;

    double r          = rsi->values[i];
    const char* level = "";

    if (r >= RSI_OVERBOUGHT)
      level = ANSI_COLOR_RED "[OVERBOUGHT]" ANSI_COLOR_RESET;
    else if (r <= RSI_OVERSOLD)
      level = ANSI_COLOR_GREEN "[OVERSOLD]" ANSI_COLOR_RESET;
    else if (r >= RSI_MIDDLE)
      level = ANSI_COLOR_YELLOW "[BULLISH]" ANSI_COLOR_RESET;
    else
      level = ANSI_COLOR_BLUE "[BEARISH]" ANSI_COLOR_RESET;

    // Visual bar
    int bar_len = (int)(r / 5.0);
    char bar[22];
    for (int b = 0; b < 20; b++)
      bar[b] = (b < bar_len) ? '#' : '-';
    bar[20] = '\0';

    printf(ANSI_COLOR_BLUE "%-12s" ANSI_COLOR_RESET " | ", ds->candles[i].date);
    printf(ANSI_COLOR_GREEN "C" ANSI_COLOR_RESET " %9.2lf | ", ds->candles[i].close);
    printf(ANSI_COLOR_RED "RSI" ANSI_COLOR_RESET " %5.1f %s %s\n", r, bar, level);
  }
  printf("\n");
}