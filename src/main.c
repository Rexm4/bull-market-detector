#include <stdio.h>
#include "data.h"
#include "pivot.h"
#include "rsi.h"

#define CANDLES_TO_SHOW 30
#define RSI_INPUT       15

int main() {
  //Print project banner message

  //Get parameters

  //Load candle data
  Dataset* ds = dataset_create(512);
  if (load_csv(ds, "data-example.csv") < 0) {
    dataset_free(ds);
    return 1;
  }

  //Calculate RSI
  RSISeries* rsi = rsi_calculate(ds, RSI_INPUT);
  if (!rsi) {
    dataset_free(ds);
    return 1;
  }

  //Detect pivots

  //Final result
  printf("\n");
  print_candles(ds, CANDLES_TO_SHOW);

  rsi_print(rsi, ds, CANDLES_TO_SHOW);

  dataset_print_summary(ds);

  //Clean up
  dataset_free(ds);
  rsi_free(rsi);
  return 0;
}