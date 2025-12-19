#include <math.h>
#include <stdio.h>
#include <algorithm>
#include "intrin.h"
#include "logger.h"

using namespace std;

void CAXPYSerial(int N, int cond[], int a, int X[], int Y[]) {
  int i;
  for (i = 0; i < N; i++) {
    if (cond[i]) Y[i] = a * X[i] + Y[i];
  }
}

// implementation of relu using instrinsics
void CAXPYVector(int N, int cond[], int a, int X[], int Y[]) {
  // need a bunch of vec registers
  __cs295_vec_int cond_v, X_v, Y_v;
  __cs295_vec_int a_v;
  __cs295_vec_int temp_v;  // temp for doing the math
  __cs295_vec_int zeros_v;
  
  // broadcast scalar a to all lanes so we can multiply
  a_v = _cs295_vset_int(a);
  
  // setup zeros for checking conditions
  zeros_v = _cs295_vset_int(0);
  
  // process vlen chunks
  // n might not divide evenly so gotta watch out
  for (int i = 0; i < N; i += VLEN) {
    // see how many elements left to process
    int width;
    if (N - i < VLEN) {
      // last one might be partial
      width = N - i;
    } else {
      // do full vlen
      width = VLEN;
    }
    
    // active lane mask for boundry handling
    __cs295_mask maskActive = _cs295_init_ones(width);
    
    // load the condition values
    _cs295_vload_int(cond_v, cond + i, maskActive);
    
    // make mask where conditon is true (anything > 0 basicly)
    __cs295_mask mask_cond_true;
    _cs295_vgt_int(mask_cond_true, cond_v, zeros_v, maskActive);
    
    // combine both masks - need active AND condition true
    __cs295_mask mask_active_and_cond = _cs295_mask_and(maskActive, mask_cond_true);
    
    // load x and y but only where we need to compute
    _cs295_vload_int(X_v, X + i, mask_active_and_cond);
    _cs295_vload_int(Y_v, Y + i, mask_active_and_cond);
    
    // do the multiply: temp = a * x
    _cs295_vmult_int(temp_v, a_v, X_v, mask_active_and_cond);
    
    // now add y: y = temp + y which is a*x + y
    _cs295_vadd_int(Y_v, temp_v, Y_v, mask_active_and_cond);
    
    // write back to y array only where conditon was tru
    _cs295_vstore_int(Y + i, Y_v, mask_active_and_cond);
  }
}