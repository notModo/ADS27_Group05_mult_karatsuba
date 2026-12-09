#include<iostream>
#include<cstdint>
//#include<ADS_metrics.hpp>
using namespace std;

class LimbBuffer{
  public:
    LimbBuffer() = default; 
    explicit LimbBuffer(size_t cap){
      capacity = cap;
      length = 0;
      if(cap>0) limbs = new uint64_t[cap]{};
      };
    ~LimbBuffer(){  //deconstructur member of the class
      delete[] limbs;
    }
    
 //-------->   MISSING TO ADD: Move, copy and move.  <-----------
    
    uint64_t* limbs = nullptr;
    size_t capacity = 0; //max it can hold
    size_t length = 0;  //real holding
 };

LimbBuffer basicMultiply(const LimbBuffer& a, const LimbBuffer& b){
  if(a.length == 0 || b.length == 0){
    return LimbBuffer{};
  }
  LimbBuffer r;
  r.capacity = r.length = a.length + b.length;
  r.limbs = new uint64_t[r.length]{};
  
  for(size_t i = 0; i < a.length; i++){
    uint64_t carry = 0;
    for(size_t j=0; j<b.length;j++){
        __uint128_t temp = (__uint128_t)a.limbs[i] * b.limbs[j] + r.limbs[i+j] + carry; 
        r.limbs[i+j] = (uint64_t)temp; // cast the low part 
        carry = (uint64_t)(temp>>64); // now we can cast temp>>64 (shifts) and get the high part
    }
    r.limbs[i + b.length] = carry;
  }

  while(r.length > 0 && r.limbs[r.length -1]==0){
    --r.length;
  }
  return r;
}

LimbBuffer add(const LimbBuffer& a, const LimbBuffer& b){  // fun that handles the sum between highs and lows
    LimbBuffer r;
    size_t greatest = (a.length > b.length) ? a.length : b.length;
    r.capacity = r.length = greatest + 1; // +1 needed in case there is an extra one to carry. 
    r.limbs = new uint64_t[greatest+1]{}; // again +1 needed for a possibe extra.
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
    }
    r.limbs[greatest] = carry;
    while(r.length > 0 && r.limbs[r.length -1]==0){
      --r.length;
    }
    return r;
}

LimbBuffer subtract(const LimbBuffer& a, const LimbBuffer& b){
  if(a.length == 0) return LimbBuffer{};
  LimbBuffer r;
  r.capacity = r.length = a.length;
  r.limbs = new uint64_t[a.length]{};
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
  }
    while(r.length > 0 && r.limbs[r.length -1]==0){
      --r.length;
    }
    return r;
}


void addInPlace(LimbBuffer& r, const LimbBuffer& z, size_t offset){ //  this helper func here is super duper important in order to place in the middle terms in karatsuba (bd, ac)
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
  }
  size_t p = offset + z.length;
  while(carry != 0 && p < r.length){
    r.limbs[p] += carry;
    carry = (r.limbs[p] == 0) ? 1 : 0;
    ++p;
  }
}


LimbBuffer splitNum(const LimbBuffer& x, size_t from, size_t to){
  if(to > x.length) to = x.length;
  if(from >= to) return LimbBuffer{}; //return empty buffer if 0
  LimbBuffer r;
  r.length = r.capacity = to - from;
  r.limbs = new uint64_t[r.length];
  for(size_t i=0; i < r.length; ++i){
    r.limbs[i] = x.limbs[from + i];
  }
    while(r.length > 0 && r.limbs[r.length -1]==0){
      --r.length;
    }
return r;
}

LimbBuffer multiply(const LimbBuffer& a, const LimbBuffer& b /*MultiplicationMetrics& m*/){ // taking binary numbers as input.
  //1. Base cases 
  if(a.length == 0 || b.length == 0){
    return LimbBuffer{}; //empty buffer, 0
  }
  size_t greatest = (a.length > b.length) ? a.length : b.length;
  if(greatest <= 32) return basicMultiply(a,b); //This is where karatsuba fails and a normal multiplication thrives             
 
  //2. Split position 
  size_t split = greatest/2;
  
  //3.  Splitting into high part and low part 

  LimbBuffer aHigh = splitNum(a, split, a.length); // high part of first number (LimbBuffer a)
  LimbBuffer aLow = splitNum(a, 0, split);  // low part of first number (LimbBuffer a)
  LimbBuffer bHigh = splitNum(b, split, b.length); // high part of second number (LimbBuffer b)
  LimbBuffer bLow = splitNum(b, 0, split); //  low part of second number (LimbBuffer b)

  //4. Summing (third rec. call)
  LimbBuffer sumA = add(aHigh,aLow);
  LimbBuffer sumB = add(bHigh,bLow);

  //4. Multiplication done recusively 
  
  LimbBuffer ac = multiply(aHigh,bHigh);
  LimbBuffer db = multiply(aLow,bLow);
  LimbBuffer abcd = multiply(sumA,sumB);

  //5. Middle terms 

  LimbBuffer temp = subtract(abcd,ac);
  LimbBuffer mid = subtract(temp,db);

  LimbBuffer result;
  result.capacity = a.length + b.length;
  result.length = result.capacity;
  result.limbs = new uint64_t[result.capacity]{};
  
  addInPlace(result,db,0);
  addInPlace(result,mid,split);
  addInPlace(result,ac,2*split);

  while(result.length>0 && result.limbs[result.length-1]==0){
    --result.length;
  }

  return result;
}




int main(){
  LimbBuffer a; 
  a.capacity = 10;
  a.limbs = new uint64_t[a.capacity]{};
  a.length = 0;
  LimbBuffer b;
  b.capacity = 10;
  b.limbs = new uint64_t[b.capacity]{};
  b.length=0;

  multiply(a,b);
  return 0;
}

