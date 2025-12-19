#include "intrin.h"
#include "logger.h"
#include <algorithm>
#include <math.h>
#include <stdio.h>
using namespace std;

int SoASerial(int *values, int N)
{
  int sum = 0;
  for (int i = 0; i < N; i++)
  {
    sum += values[i];
  }

  return sum;
}
// Assume N % VLEN == 0
// Assume VLEN is a power of 2
int SoAVector(int *values, int N) {
  // keep track of total as we go thru chunks
  int total_sum = 0;
  
  // go thru vlen at a time
  for (int i = 0; i < N; i =i+ VLEN) {
    __cs295_vec_int values_v;// load 8 vals into vector reg

    __cs295_mask maskAll = _cs295_init_ones(VLEN);
    _cs295_vload_int(values_v,values + i, maskAll);
    
    // gotta do tree reduction here to add all 8
    // basicly use hadd and interleave to combine
    



    // first add neighbors: [0 1 2 3 4 5 6 7] -> [0+1 0+1 2+3 2+3 4+5 4+5 6+7 6+7]
    __cs295_vec_int temp_v;
    _cs295_hadd_int(temp_v, values_v);
    __cs295_vec_int interleaved_v; // interleave moves evens to front: [0+1 0+1 2+3 2+3 4+5 4+5 6+7 6+7] -> [0+1 2+3 4+5 6+7 0+1 2+3 4+5 6+7]
    _cs295_interleave_int(interleaved_v, temp_v);
    
    __cs295_vec_int temp2_v; // add again to get groups of 4
    _cs295_hadd_int(temp2_v,interleaved_v);
    __cs295_vec_int interleaved2_v;
    _cs295_interleave_int(interleaved2_v, temp2_v);
    
    //final add gets us sum of all 8 elemnts
    __cs295_vec_int final_v;
    _cs295_hadd_int(final_v,interleaved2_v);
    total_sum += final_v.value[0];
  }
  
  return total_sum;
}
