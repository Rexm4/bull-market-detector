#ifndef RSI_H__
#define RSI_H__

#include "data.h"

#define RSI_PERIOD_DEFAULT 14
#define RSI_OVERBOUGHT     70.0
#define RSI_OVERSOLD       30.0
#define RSI_MIDDLE         50.0

typedef struct {
  double* values;
  int count;
  int period;
} RSISeries;

RSISeries* rsi_calculate(const Dataset* ds, int period);
void rsi_free(RSISeries* rsi);
void rsi_print(const RSISeries* rsi, const Dataset* ds, int n);

#endif  //RSI_H__
