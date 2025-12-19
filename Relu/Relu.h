#include "intrin.h"
#include "logger.h"
#include <algorithm>
#include <math.h>
#include <stdio.h>
using namespace std;

void ReluSerial(int *values, int *output, int N)
{
  for (int i = 0; i < N; i++)
  {
    int x = values[i];
    if (x < 0)
    {
      output[i] = 0;
    }
    else
    {
      output[i] = x;
    }
  }
}

// implementation of relu using instrinsics
void ReluVector(int *values, int *output, int N)
{
  // need vector regs to hold the data
  __cs295_vec_int values_v;
  __cs295_vec_int zeros_v;
  
  // setup zeros vec for comparision later
  zeros_v = _cs295_vset_int(0);
  
  // go thru array VLEN at a time
  // n is always multiple of vlen here so no worries
  for (int i = 0; i < N; i = i + VLEN)
  {
    __cs295_mask maskAll = _cs295_init_ones(VLEN);     // turn on all lanes since we procesing everything
    _cs295_vload_int(values_v, values + i, maskAll); // load thea 8 elems from arr in vec reg
    __cs295_mask mask_negative; // check which r negative ie <0

    _cs295_vlt_int(mask_negative, values_v, zeros_v, maskAll);
    _cs295_vstore_int(output + i, zeros_v, mask_negative);// store zeros where things are negativw

    
    __cs295_mask mask_non_negative = _cs295_mask_not(mask_negative);// flip the mask to get non-negative ones
    _cs295_vstore_int(output + i, values_v, mask_non_negative);     // store orignal values for the non-negative stuff

  }
}