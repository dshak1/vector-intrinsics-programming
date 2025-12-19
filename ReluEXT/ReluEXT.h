#include "intrin.h"
#include "logger.h"
#include <algorithm>
#include <math.h>
#include <stdio.h>
using namespace std;

void ReluSerial(int *values, int *output, int N)
{
  for (int i= 0; i < N; i++)
  {
    int x = values[i];
    if (x< 0)
    {
      output[i]= 0;
    }
    else
    {
      output[i] =x;
    }
  }
}

// implementation of relu using intrincs
void ReluVector(int *values, int *output,int N)
{
  // vec regs to hold stuff
  __cs295_vec_int values_v;
  __cs295_vec_int zeros_v;
  
  // init zeros vector for comparing
  zeros_v = _cs295_vset_int(0);
  
  // loop thru vlen chunks at a time
  // n might not be mutiple of vlen so gotta handle that
  for (int i = 0; i <N; i += VLEN)
  {
    //fins out how many lanes we acc need
    int width;
    if (N - i <VLEN) {
      width = N - i; // last iteration - only do remainig ones
    } else {
      width = VLEN; // normal case just do all 8
    }
    
    __cs295_mask maskActive = _cs295_init_ones(width);// make mask for which lanes r active (boundry stuff)
    _cs295_vload_int(values_v,values + i, maskActive); // load elements but only active lanes matter

    __cs295_mask mask_negative;    // chekc which values are negative
    _cs295_vlt_int(mask_negative,values_v, zeros_v, maskActive);
    
    // put together masks where well need need both active n negative
    __cs295_mask mask_active_and_negative= _cs295_mask_and(maskActive, mask_negative);
    



    _cs295_vstore_int(output +i, zeros_v,mask_active_and_negative); // write zeros where its negaitve and active
    __cs295_mask mask_non_negative = _cs295_mask_not(mask_negative);// flip mask for non neg
    __cs295_mask mask_active_and_non_negative = _cs295_mask_and(maskActive, mask_non_negative);    // combine again for active and non-negativ

    




    // write orig. where non-negative and active 
    _cs295_vstore_int(output+ i, values_v,mask_active_and_non_negative);
  }
}