#include <stdio.h>
#include "data.h"
#include "pivot.h"
#include "rsi.h"

#define ANSI_COLOR_RED   "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_BLUE  "\x1b[34m"
#define ANSI_COLOR_RESET "\x1b[0m"

int main() {
    //Print project banner message

    //Get parameters

    //Load candle data
    Dataset* ds = dataset_create(512);
    if (load_csv(ds, "data-example.csv") < 0) {
        dataset_free(ds);
        return 1;
    }

    printf("CSV loaded\n");
    for (int i = 0; i < ds->count; i++) {
        printf(ANSI_COLOR_BLUE "%s" ANSI_COLOR_RESET " | ", ds->candles[i].date);
        printf(ANSI_COLOR_GREEN "O" ANSI_COLOR_RESET " %9.2lf | ", ds->candles[i].open);
        printf(ANSI_COLOR_GREEN "H" ANSI_COLOR_RESET " %9.2lf | ", ds->candles[i].high);
        printf(ANSI_COLOR_GREEN "L" ANSI_COLOR_RESET " %9.2lf | ", ds->candles[i].low);
        printf(ANSI_COLOR_GREEN "C" ANSI_COLOR_RESET " %9.2lf | ", ds->candles[i].close);
        printf(ANSI_COLOR_RED "V" ANSI_COLOR_RESET " %12ld\n", ds->candles[i].volume);
    }

    //Show candles

    //Calculate RSI

    //Show RSI

    //Detect pivots

    //Final result

    //Clean up
    dataset_free(ds);
    return 0;
}