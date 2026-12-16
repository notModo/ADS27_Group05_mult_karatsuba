#pragma once 
#include<cstdint>
#include <cstddef>
#include "ADS_metrics.hpp"


extern size_t greatest_cutoff;


class LimbBuffer{
  public:
    LimbBuffer() = default; 
    explicit LimbBuffer(size_t cap){
      capacity = cap;
      length = 0;
      if(cap>0) limbs = new uint64_t[cap]{};
      }
    ~LimbBuffer(){  //deconstructur member of the class
      delete[] limbs;
    }
    
 // copy constructor that builds a new LimbBuffer from another one 
    LimbBuffer(const LimbBuffer& c){
      capacity = c.capacity;
      length = c.length;
      if(capacity > 0){
        limbs = new uint64_t[capacity]{};
        for(size_t i=0; i < length; ++i){
          limbs[i] = c.limbs[i];
        }
      }
    }
    
  
    // copy that overwrites an already existing one 
    LimbBuffer& operator=(const LimbBuffer& other){
      if (this != &other) {
        uint64_t* allNew = nullptr;
        if(other.capacity > 0){
          allNew = new uint64_t[other.capacity]{};
          for(size_t i=0; i < other.length; ++i){
            allNew[i] = other.limbs[i];
          }
        }
      delete[] limbs;
      limbs = allNew;
      capacity = other.capacity;
      length = other.length;
      }
      return *this; 
    }


    // move constructor 
    LimbBuffer(LimbBuffer&& other) noexcept : limbs(other.limbs), capacity(other.capacity), length(other.length){
      other.limbs = nullptr;
      other.capacity = 0;
      other.length = 0;
    }



    // move op 
    LimbBuffer& operator=(LimbBuffer&& other) noexcept{
      if (this != &other){
        delete[] limbs;
        limbs = other.limbs;
        capacity = other.capacity;
        length = other.length;
        other.limbs = nullptr;
        other.capacity = 0;
        other.length = 0;
      }
      return *this;
    }

    uint64_t* data() noexcept{
      return limbs;
    } 
    const uint64_t* data() const noexcept {
      return limbs;
    }

    // resize fun 
    void resize(size_t newSize){
      if(newSize <= capacity){
        for(size_t i=length; i <newSize; ++i){
          limbs[i]=0;
        }
        length = newSize;
      }
        else{
          uint64_t* bigger = new uint64_t[newSize]{};
          for(size_t i= 0; i < length; ++i){
            bigger[i] = limbs[i];
          }
          delete[] limbs;
          limbs = bigger;
          capacity = newSize;
          length = newSize;
        }
    }

    uint64_t* limbs = nullptr;
    size_t capacity = 0; //max it can hold
    size_t length = 0;  //real holding
 };


LimbBuffer basicMultiply(const LimbBuffer& a, const LimbBuffer& b, heritage::MultiplicationMetrics& m);
LimbBuffer multiply(const LimbBuffer& a, const LimbBuffer& b, heritage::MultiplicationMetrics& m);




