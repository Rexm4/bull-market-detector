#ifndef DATA_H__
#define DATA_H__

#define MAX_CANDLES 10000
#define DATE_LEN    16
#define LINE_LEN    256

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

typedef enum {
  ORDER_UNKNOWN = 0,
  ORDER_ASCENDING,
  ORDER_DESCENDING,
} DataOrder;

Dataset* dataset_create(int initial_capacity);
void dataset_free(Dataset* ds);

int load_csv(Dataset* ds, const char* filename);
void generate_sim_data();

void print_candles(Dataset* ds, int n);
void dataset_print_summary(Dataset* ds);

#endif  //DATA_H__