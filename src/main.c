#include <stdio.h>
#include "data.h"
#include "pivot.h"
#include "rsi.h"

int main() {
    //Print project banner message

    //Get parameters

    //Load candle data
    Dataset* ds = dataset_create(512);
    if (load_csv(ds, "data-example.csv") < 0) {
        dataset_free(ds);
        return 1;
    }

    print_candles(ds, 30);
    printf("\n");
    dataset_print_summary(ds);
    //Show candles

    //Calculate RSI

    //Show RSI

    //Detect pivots

    //Final result

    //Clean up
    dataset_free(ds);
    return 0;
}