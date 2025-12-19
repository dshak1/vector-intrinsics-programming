#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <algorithm>
#include "intrin.h"
#include "logger.h"

using namespace std;

void imaxSerial(int *values, int *output, int N) {
  int x = 0xffffffff;
  int index = 0;
  for (int i = 0; i < N; i++) {
    if (values[i] > x) {
      x = values[i];
      index = i;
    }
  }
  *output = index;
}

// implementation of imax using instrinsics
void imaxVector(int *values, int *output, int N) {
  // global max and its index across all iterations
  int global_max = 0xffffffff;  // start at -1
  int global_index = 0;
  
  for (int i = 0; i < N; i = i + VLEN) {
    int width;
    if (N - i < VLEN) {
      width = N - i; 
    } else {
      width = VLEN;
    }
    
    __cs295_mask maskActive = _cs295_init_ones(width);
    __cs295_vec_int values_v;
    _cs295_vload_int(values_v, values + i, maskActive);
    
    __cs295_vec_int current_max_v = _cs295_vset_int(global_max);
    __cs295_mask mask_greater;
    _cs295_vgt_int(mask_greater, values_v, current_max_v, maskActive);
    __cs295_mask mask_valid_greater = _cs295_mask_and(maskActive, mask_greater);
    
    int num_greater = _cs295_cntbits(mask_valid_greater);
    if (num_greater > 0) {
      //find 1st elem thats greater ie leftmost
      int local_idx = _cs295_firstbit(mask_valid_greater);
      global_max = values_v.value[local_idx];
      global_index = i + local_idx;
      
      // now check if there r more elements greater than this new max iterate through remiaining elements in chunk
      for (int j = local_idx + 1; j < width; j++) {
        if (values_v.value[j] > global_max) {
          global_max = values_v.value[j];
          global_index = i + j;
        }
      }
    }
  }
  
  *output = global_index;
}