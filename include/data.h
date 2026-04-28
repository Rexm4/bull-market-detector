#ifndef DATA_H__
#define DATA_H__

#define DATE_LEN 16

typedef struct {
    char date[DATE_LEN];
    double open;
    double high;
    double low;
    double close;
    long int volume;
} Candle;

typedef struct {
    Candle* candles;
    int count;
    int capacity;
} Dataset;

Dataset* dataset_create();

int load_csv();

void generate_sim_data();

void free_candle_array();

void print_candles();

#endif  //DATA_H__