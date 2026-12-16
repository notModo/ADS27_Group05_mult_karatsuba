#include "karatsuba.hpp"
// #include<iostream>
// using namespace std; 

size_t greatest_cutoff = 32;

LimbBuffer basicMultiply(const LimbBuffer& a, const LimbBuffer& b, heritage::MultiplicationMetrics& m){
  if(a.length == 0 || b.length == 0){
    return LimbBuffer{};
  }
  LimbBuffer r(a.length + b.length);
  ++m.alloc_count;
  r.resize(a.length + b.length);
  
  for(size_t i = 0; i < a.length; i++){
    uint64_t carry = 0;
    for(size_t j=0; j<b.length;j++){
        __uint128_t temp = (__uint128_t)a.limbs[i] * b.limbs[j] + r.limbs[i+j] + carry; 
        r.limbs[i+j] = (uint64_t)temp; // cast the low part 
        carry = (uint64_t)(temp>>64); // now we can cast temp>>64 (shifts) and get the high part
        ++m.limb_ops;
        ++m.bit_shifts;
    }
    r.limbs[i + b.length] = carry;
  }

  while(r.length > 0 && r.limbs[r.length -1]==0){
    --r.length;
  }
  return r;
}

LimbBuffer add(const LimbBuffer& a, const LimbBuffer& b, heritage::MultiplicationMetrics& m){  // fun that handles the sum between highs and lows
    size_t greatest = (a.length > b.length) ? a.length : b.length;
    LimbBuffer r(greatest+1);
    ++m.alloc_count;
    r.resize(greatest+1); // again +1 needed for a possibe extra.
    uint64_t carry = 0;
    for(size_t i = 0; i < greatest; ++i){
      uint64_t x = i < a.length ? a.limbs[i] : 0; //take from a if in a 
      uint64_t y = i < b.length ? b.limbs[i] : 0; //take from b if in b 
      uint64_t sum = x+y;
      uint64_t carry1 = sum < x ? 1 : 0;
      uint64_t sum2 = sum + carry;
      uint64_t carry2 = sum2 < sum ? 1 : 0;
      r.limbs[i] = sum2;  //store limb 
      carry = carry1 | carry2; // carry to next limb
      ++m.limb_ops;                          
    }
    r.limbs[greatest] = carry;
    while(r.length > 0 && r.limbs[r.length -1]==0){
      --r.length;
    }
    return r;
}

LimbBuffer subtract(const LimbBuffer& a, const LimbBuffer& b, heritage::MultiplicationMetrics& m){
  if(a.length == 0) return LimbBuffer{};
  LimbBuffer r(a.length);
  ++m.alloc_count;
  r.resize(a.length);
  uint64_t borrow = 0; // declaration of borrow.
  for(uint64_t i=0; i < a.length; ++i){
    uint64_t x = a.limbs[i];
    uint64_t y = i < b.length ? b.limbs[i] : 0;
    uint64_t diff = x - y;
    uint64_t borrow1 = x < y ? 1 : 0;
    uint64_t diff2 = diff - borrow;
    uint64_t borrow2 = diff < borrow ? 1 : 0;
    r.limbs[i] = diff2;
    borrow = borrow1 | borrow2;
    ++m.limb_ops;
  }
    while(r.length > 0 && r.limbs[r.length -1]==0){
      --r.length;
    }
    return r;
}


void addInPlace(LimbBuffer& r, const LimbBuffer& z, size_t offset, heritage::MultiplicationMetrics& m){ //  this helper func here is super duper important in order to place in the middle terms in karatsuba (bd, ac)
  if (z.length==0) return;
  uint64_t carry = 0;
  for(size_t i=0; i < z.length; i++){
    uint64_t x = r.limbs[offset+i];
    uint64_t y = z.limbs[i];
    uint64_t sum = x + y;
    uint64_t carry1 = sum < x ? 1 : 0;
    uint64_t sum2 = sum + carry;
    uint64_t carry2 = sum2 < sum ? 1 : 0;
    r.limbs[offset+i] = sum2;
    carry = carry1 | carry2;
    ++m.limb_ops;
  }
  size_t p = offset + z.length;
  while(carry != 0 && p < r.length){
    r.limbs[p] += carry;
    carry = (r.limbs[p] == 0) ? 1 : 0;
    ++p;
  }
}


LimbBuffer splitNum(const LimbBuffer& x, size_t from, size_t to, heritage::MultiplicationMetrics& m){
  if(to > x.length) to = x.length;
  if(from >= to) return LimbBuffer{}; //return empty buffer if 0
  LimbBuffer r(to - from);
  ++m.alloc_count;
  r.resize(to - from);
  for(size_t i=0; i < r.length; ++i){
    r.limbs[i] = x.limbs[from + i];
  }
    while(r.length > 0 && r.limbs[r.length -1]==0){
      --r.length;
    }
return r;
}





static LimbBuffer multiplyImplementation(const LimbBuffer& a, const LimbBuffer& b, heritage::MultiplicationMetrics& m, size_t depth){ // taking binary numbers as input.
  
  if(depth > m.max_depth) m.max_depth = depth; 
  
  //1. Base cases 
  if(a.length == 0 || b.length == 0){
    return LimbBuffer{}; //empty buffer, 0
  }
  size_t greatest = (a.length > b.length) ? a.length : b.length;
  if(greatest <= greatest_cutoff) return basicMultiply(a,b,m); //This is where karatsuba fails and a normal multiplication thrives             
 
  //2. Split position 
  size_t split = greatest/2;
  
  //3.  Splitting into high part and low part 

  LimbBuffer aHigh = splitNum(a, split, a.length,m); // high part of first number (LimbBuffer a)
  LimbBuffer aLow = splitNum(a, 0, split,m);  // low part of first number (LimbBuffer a)
  LimbBuffer bHigh = splitNum(b, split, b.length,m); // high part of second number (LimbBuffer b)
  LimbBuffer bLow = splitNum(b, 0, split,m); //  low part of second number (LimbBuffer b)

  //4. Summing (third rec. call)
  LimbBuffer sumA = add(aHigh,aLow,m);
  LimbBuffer sumB = add(bHigh,bLow,m);

  //4. Multiplication done recusively 
  
  LimbBuffer ac = multiplyImplementation(aHigh,bHigh,m, depth+1);
  LimbBuffer db = multiplyImplementation(aLow,bLow,m,depth+1);
  LimbBuffer abcd = multiplyImplementation(sumA,sumB,m,depth+1);

  //5. Middle terms 

  LimbBuffer temp = subtract(abcd,ac,m);
  LimbBuffer mid = subtract(temp,db,m);

  LimbBuffer result(a.length + b.length);
  ++m.alloc_count;
  result.resize(a.length + b.length);
  
  addInPlace(result,db,0,m);
  addInPlace(result,mid,split,m);
  addInPlace(result,ac,2*split,m);

  while(result.length>0 && result.limbs[result.length-1]==0){
    --result.length;
  }

  return result;
}

LimbBuffer multiply(const LimbBuffer& a, const LimbBuffer& b, heritage::MultiplicationMetrics& m){
  return multiplyImplementation(a,b,m, 1);
}



/* -----> THIS MAIN WAS USED FOR INITIAL TESTING PURPOUSES <-----
int main(){
  heritage::MultiplicationMetrics m;
  LimbBuffer a(2);
  a.resize(2);
  a.data()[0] = 0xFFFFFFFFFFFFFFFFULL;
  a.data()[1] = 0xFFFFFFFFFFFFFFFFULL;

  LimbBuffer b(2);
  b.resize(2);
  b.data()[0] = 0xFFFFFFFFFFFFFFFFULL;
  b.data()[1] = 0xFFFFFFFFFFFFFFFFULL;

  LimbBuffer r = multiply(a, b, m);
  for (size_t i = 0; i < r.length; ++i)
    cout << hex << r.data()[i] << "\n";
  return 0;
}
*/
