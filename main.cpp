#include<iostream>
//#include<ADS_metrics.hpp>
using namespace std;

class LimbBuffer{
  public:
  uint64_t* limbs;
  size_t capacity; 
  size_t length;
};


LimbBuffer multiply(const LimbBuffer& a, const LimbBuffer& b /*MultiplicationMetrics& m*/){ // taking binary numbers as input.
  //1. Base cases 
  if(a.length == 0 || b.length == 0){
    return LimbBuffer{}; //empty buffer, 0
  }
  size_t greatest = (a.length > b.length) ? a.length : b.length;
  
  //2. Splitting the numbers
  size_t split = greatest/2;
  
  //3.  Splitting into high part and low part 

  LimbBuffer aHigh; // high part of first number (LimbBuffer a)
  aHigh.capacity = aHighLen;
  aHigh.limbs = new uint64_t[aHighLen]{};
  for(size_t i=0; i< aHighLen; ++i){
      aHigh.limbs[i] = limbs[split+i];
    }
  aHigh.length = aHighLen;


  LimbBuffer aLow;  // low part of first number (LimbBuffer a)
  aLow.capacity = aLowLen;
  aLow.limbs = new uint64_t[aLowLen]{};
  for(size_t i=0; i< aLowLen; ++i){
    aLow.limbs[i] = limbs[split+i];
  }
  aLow.length = aLowLen;


  LimbBuffer bHigh; // high part of second number (LimbBuffer b)
  
  bHigh.capacity = bHighLen;
  bHigh.limbs = new uint64_t[bHighLen]{};
  for(size_t i=0; i< bHighLen; ++i){
      bHigh.limbs[i] = limbs[split+i];
    }
  bHigh.length = bHighLen;


  LimbBuffer bLow; //  low part of second number (LimbBuffer b)
  bLow.capacity = bLowLen;
  bLow.limbs = new uint64_t[bLowLen]{};
  for(size_t i=0; i< bLowLen; ++i){
    bLow.limbs[i] = limbs[split+i];
  }
  bLow.length = bLowLen;


  //4. Multiplication done recusively 
  

}

void deconstructor(const LimbBuffer& a, const LimbBuffer& b){
  delete[] a.limbs;
  delete[] b.limbs;
}


int main(){
  LimbBuffer a;
  a.capacity = 10;
  a.limbs = new uint64_t[a.capacity]{};
  a.length = 0;
  LimbBuffer b;
  b.capacity = 10;
  b.limbs = new uint64_t[a.capacity]{};
  b.length=0;


  deconstructor(a,b);
  return 0;
}

